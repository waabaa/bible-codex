import { promises as fs } from 'fs'
import path from 'path'
import { performance } from 'perf_hooks'

import { NextRequest } from 'next/server'

import { supabaseAdmin } from '@/lib/serverSupabase'
import {
  TRANSLATION_CODES,
  TRANSLATION_MAP,
  TRANSLATION_LANG_MAP,
} from '@/lib/translations'
import {
  CHINESE_SYNONYMS,
  ENGLISH_SYNONYMS,
  JAPANESE_SYNONYMS,
  KOREAN_SYNONYMS,
} from '@/lib/synonyms'
import { recordCounter, recordLatency } from '@/lib/searchMetrics'
import { isLocalSearchConfigured, searchHymnsLocal, searchScripturesLocal } from '@/lib/localSearch'
import { logSearchEvent } from '@/lib/searchLogger'
export const runtime = 'nodejs'

type SearchBody = {
  query: string
  translationCode?: string
  limit?: number
  offset?: number
  mode?: 'fulltext' | 'semantic'
}

type SearchResult = {
  translationCode: string
  translationTitle?: string
  results: unknown[]
  hasMore: boolean
  offset: number
  keywords?: string[]
}

type JsonResponse = {
  groups: SearchResult[]
}

type SearchOptions = {
  forceRefresh?: boolean
  skipLog?: boolean
  allowCacheWrite?: boolean
}

type PrewarmConfig = {
  verses?: Record<string, string[]>
  keywords?: Record<string, string[]>
  logs?: {
    top_queries?: string[]
    top_korean?: string[]
    top_english?: string[]
    top_japanese?: string[]
    top_chinese?: string[]
  }
}

const CACHE_TTL = 60 * 1000
const searchCache = new Map<string, { expires: number; data: JsonResponse }>()

const USE_LOCAL_SQLITE =
  process.env.SEARCH_USE_SQLITE === '1' && isLocalSearchConfigured()

const PREWARM_FILE = path.join(process.cwd(), 'apps/web/data/prewarm-queries.json')
const PREWARM_LIMIT = Number(process.env.SEARCH_PREWARM_LIMIT ?? '60')
let prewarmTriggered = false

function json(data: JsonResponse, init?: ResponseInit) {
  return new Response(JSON.stringify(data), {
    ...(init ?? {}),
    headers: {
      'Content-Type': 'application/json',
      ...(init?.headers ?? {}),
    },
  })
}

const HANGUL_REGEX = /[가-힣]/
const CYRILLIC_REGEX = /[\u0400-\u04FF]/
const KANA_REGEX = /[\u3040-\u30FF]/
const HAN_REGEX = /[\u4E00-\u9FFF]/
const LATIN_REGEX = /[A-Za-z]/

const LANGUAGE_SYNONYMS: Record<string, Record<string, string[]>> = {
  ko: KOREAN_SYNONYMS,
  en: ENGLISH_SYNONYMS,
  ja: JAPANESE_SYNONYMS,
  zh: CHINESE_SYNONYMS,
}

function detectTranslationCodes(query: string): { codes: string[]; languages: Set<string> } {
  const languages = new Set<string>()
  if (HANGUL_REGEX.test(query)) languages.add('ko')
  if (CYRILLIC_REGEX.test(query)) languages.add('ru')
  const hasKana = KANA_REGEX.test(query)
  if (hasKana) languages.add('ja')
  if (HAN_REGEX.test(query)) {
    languages.add('zh')
    if (!hasKana) languages.add('ja')
  }
  if (LATIN_REGEX.test(query)) {
    languages.add('en')
    languages.add('az')
  }

  if (languages.size === 0) {
    return { codes: TRANSLATION_CODES, languages: new Set(['ko', 'en', 'az', 'zh', 'ja', 'ru']) }
  }

  const selected = TRANSLATION_CODES.filter((code) => languages.has(TRANSLATION_LANG_MAP[code]))
  return { codes: selected.length ? selected : TRANSLATION_CODES, languages }
}

function escapeTerm(term: string) {
  return term.replace(/"/g, '\\"')
}

interface QueryVariants {
  primaryQuery: string
  primaryKeywords: string[]
  fallbackQuery?: string
  fallbackKeywords: string[]
}

function buildQueryVariants(query: string, languages: Set<string>): QueryVariants {
  const tokens = query.trim().split(/\s+/).filter(Boolean)
  const normalizedTokens = tokens.map((token) => token.replace(/[\"']/g, ''))

  const fallbackParts: string[] = []
  const fallbackKeywordsSet = new Set<string>()
  let hasAdditional = false

  const findSynonyms = (token: string): string[] | undefined => {
    for (const lang of languages) {
      const dict = LANGUAGE_SYNONYMS[lang]
      if (!dict) continue
      if (dict[token]) return dict[token]
      const lowered = token.toLowerCase()
      if (lowered !== token && dict[lowered]) return dict[lowered]
    }
    return undefined
  }

  for (const token of normalizedTokens) {
    const synonyms = findSynonyms(token)

    if (!synonyms || synonyms.length === 0) {
      fallbackParts.push(`"${escapeTerm(token)}"`)
      fallbackKeywordsSet.add(token)
      continue
    }

    const uniqueSynonyms = Array.from(new Set(synonyms.map((s) => s.trim()).filter(Boolean)))
    uniqueSynonyms.forEach((syn) => fallbackKeywordsSet.add(syn))
    if (uniqueSynonyms.length === 1 && uniqueSynonyms[0] === token) {
      fallbackParts.push(`"${escapeTerm(token)}"`)
    } else {
      hasAdditional = true
      fallbackParts.push(`(${uniqueSynonyms.map((syn) => `"${escapeTerm(syn)}"`).join(' OR ')})`)
    }
  }

  if (!tokens.length) {
    return {
      primaryQuery: query,
      primaryKeywords: [],
      fallbackKeywords: [],
    }
  }

  return {
    primaryQuery: query,
    primaryKeywords: normalizedTokens,
    fallbackQuery: hasAdditional ? fallbackParts.join(' ') : undefined,
    fallbackKeywords: Array.from(fallbackKeywordsSet),
  }
}

function readCache(key: string): JsonResponse | null {
  const entry = searchCache.get(key)
  if (!entry) return null
  if (entry.expires < Date.now()) {
    searchCache.delete(key)
    return null
  }
  return entry.data
}

function writeCache(key: string, data: JsonResponse) {
  searchCache.set(key, { expires: Date.now() + CACHE_TTL, data })
  if (searchCache.size > 200) {
    const oldestKey = searchCache.keys().next().value
    if (oldestKey) searchCache.delete(oldestKey)
  }
}

async function executeSearch(body: SearchBody, options: SearchOptions = {}): Promise<JsonResponse> {
  const query = body.query
  const translationCode = body.translationCode ?? 'all'
  const limit = body.limit ?? (translationCode === 'all' ? 5 : 10)
  const offset = body.offset ?? 0
  let mode = body.mode ?? 'fulltext'
  if (USE_LOCAL_SQLITE && mode === 'semantic') {
    mode = 'fulltext'
  }
  const overallStart = performance.now()

  const detection = detectTranslationCodes(query)
  if (translationCode !== 'all' && translationCode !== 'HYMNS') {
    const lang = TRANSLATION_LANG_MAP[translationCode]
    if (lang) detection.languages.add(lang)
  }
  const variants = buildQueryVariants(query, detection.languages)

  const cacheKey = JSON.stringify({
    mode,
    translationCode,
    limit,
    offset,
    languages: Array.from(detection.languages).sort(),
    primary: variants.primaryQuery,
    fallback: variants.fallbackQuery ?? null,
  })

  if (!options.forceRefresh) {
    const cached = readCache(cacheKey)
    if (cached) {
      recordCounter('cacheHit')
      if (!options.skipLog) {
        const resultCount = cached.groups.reduce(
          (sum, group) => sum + (Array.isArray(group.results) ? group.results.length : 0),
          0,
        )
        logSearchEvent({
          query,
          translationCode,
          mode,
          resultCount,
          cacheStatus: 'hit',
          durationMs: performance.now() - overallStart,
          languages: Array.from(detection.languages),
        })
      }
      return cached
    }
  }

  recordCounter('cacheMiss')

  const pageSize = limit
  const rpcLimit = pageSize + 1
  const shouldLog = !options.skipLog

  const runHymnQuery = async (off: number): Promise<SearchResult> => {
    const hymnLimit = limit

    if (USE_LOCAL_SQLITE) {
      const { rows, usedFallback } = await searchHymnsLocal({
        query: variants.primaryQuery,
        limit: hymnLimit + 1,
        offset: off,
        primaryKeywords: variants.primaryKeywords,
        fallbackKeywords: variants.fallbackKeywords,
      })
      const hasMore = rows.length > hymnLimit
      const trimmed = hasMore ? rows.slice(0, hymnLimit) : rows
      return {
        translationCode: 'HYMNS',
        translationTitle: '찬송가',
        results: trimmed,
        hasMore,
        offset: off + trimmed.length,
        keywords:
          usedFallback && variants.fallbackKeywords.length
            ? variants.fallbackKeywords
            : variants.primaryKeywords,
      }
    }

    let primary
    try {
      recordCounter('rpcCall')
      const start = performance.now()
      primary = await supabaseAdmin.rpc('search_hymns', {
        p_query: variants.primaryQuery,
        p_limit: hymnLimit + 1,
        p_offset: off,
      })
      recordLatency('rpcLatency', performance.now() - start)
    } catch (err) {
      recordCounter('rpcError')
      throw err
    }

    let dataset = primary.data ?? []
    let usedFallback = false

    if (dataset.length === 0 && variants.fallbackQuery) {
      try {
        recordCounter('rpcCall')
        const start = performance.now()
        const secondary = await supabaseAdmin.rpc('search_hymns', {
          p_query: variants.fallbackQuery,
          p_limit: hymnLimit + 1,
          p_offset: off,
        })
        recordLatency('rpcLatency', performance.now() - start)
        if (!secondary.error && secondary.data) {
          dataset = secondary.data
          usedFallback = secondary.data.length > 0
        }
      } catch (err) {
        recordCounter('rpcError')
        throw err
      }
    }

    const hasMore = dataset.length > hymnLimit
    const trimmed = hasMore ? dataset.slice(0, hymnLimit) : dataset
    return {
      translationCode: 'HYMNS',
      translationTitle: '찬송가',
      results: trimmed,
      hasMore,
      offset: off + trimmed.length,
      keywords:
        usedFallback && variants.fallbackKeywords.length
          ? variants.fallbackKeywords
          : variants.primaryKeywords,
    }
  }

  const runScriptureQuery = async (code: string, off: number): Promise<SearchResult> => {
    if (USE_LOCAL_SQLITE) {
      const { rows, usedFallback } = await searchScripturesLocal({
        query,
        translationCode: code,
        limit: rpcLimit,
        offset: off,
        primaryKeywords: variants.primaryKeywords,
        fallbackKeywords: variants.fallbackKeywords,
      })
      const hasMore = rows.length > pageSize
      const trimmed = hasMore ? rows.slice(0, pageSize) : rows
      return {
        translationCode: code,
        translationTitle: TRANSLATION_MAP[code],
        results: trimmed,
        hasMore,
        offset: off + trimmed.length,
        keywords:
          usedFallback && variants.fallbackKeywords.length
            ? variants.fallbackKeywords
            : variants.primaryKeywords,
      }
    }

    if (mode === 'semantic') {
      if (!process.env.OPENAI_API_KEY) {
        throw new Error('OPENAI_API_KEY is not configured')
      }
      const response = await fetch(
        `${process.env.NEXT_PUBLIC_SUPABASE_URL}/functions/v1/search-semantic`,
        {
          method: 'POST',
          headers: {
            'Content-Type': 'application/json',
            Authorization: `Bearer ${process.env.SUPABASE_SERVICE_ROLE_KEY}`,
            apikey: process.env.SUPABASE_SERVICE_ROLE_KEY,
          },
          body: JSON.stringify({
            query,
            translationCode: code,
            limit: rpcLimit,
            offset: off,
            logResponse: off === 0,
          }),
        }
      )
      if (!response.ok) {
        const text = await response.text()
        throw new Error(`search-semantic failed: ${text}`)
      }
      const payload = (await response.json()) as {
        results: any[]
        translationTitle?: string
      }
      const hasMore = payload.results.length > pageSize
      const trimmed = hasMore ? payload.results.slice(0, pageSize) : payload.results
      return {
        translationCode: code,
        translationTitle:
          payload.translationTitle ?? trimmed?.[0]?.translation_title ?? TRANSLATION_MAP[code],
        results: trimmed,
        hasMore,
        offset: off + trimmed.length,
        keywords: variants.primaryKeywords,
      }
    }

    let primary
    try {
      recordCounter('rpcCall')
      const start = performance.now()
      primary = await supabaseAdmin.rpc('search_scriptures', {
        p_query: variants.primaryQuery,
        p_translation_code: code,
        p_limit: rpcLimit,
        p_offset: off,
      })
      recordLatency('rpcLatency', performance.now() - start)
    } catch (err) {
      recordCounter('rpcError')
      throw err
    }

    if (primary.error) {
      throw new Error(primary.error.message)
    }

    let dataset = primary.data ?? []
    let usedFallback = false

    if (dataset.length === 0 && variants.fallbackQuery) {
      try {
        recordCounter('rpcCall')
        const start = performance.now()
        const secondary = await supabaseAdmin.rpc('search_scriptures', {
          p_query: variants.fallbackQuery,
          p_translation_code: code,
          p_limit: rpcLimit,
          p_offset: off,
        })
        recordLatency('rpcLatency', performance.now() - start)
        if (!secondary.error && secondary.data) {
          dataset = secondary.data
          usedFallback = secondary.data.length > 0
        }
      } catch (err) {
        recordCounter('rpcError')
        throw err
      }
    }

    const hasMore = dataset.length > pageSize
    const trimmed = hasMore ? dataset.slice(0, pageSize) : dataset

    if (shouldLog && off === 0 && trimmed.length > 0) {
      await supabaseAdmin.from('search_logs').insert({
        query,
        translation_id: null,
        mode,
        response: { translationCode: code, results: trimmed },
      })
    }

    return {
      translationCode: code,
      translationTitle: trimmed?.[0]?.translation_title ?? TRANSLATION_MAP[code],
      results: trimmed,
      hasMore,
      offset: off + trimmed.length,
      keywords:
        usedFallback && variants.fallbackKeywords.length
          ? variants.fallbackKeywords
          : variants.primaryKeywords,
    }
  }

  if (translationCode === 'HYMNS') {
    const hymn = await runHymnQuery(offset)
    const response = { groups: [hymn] }
    if (options.allowCacheWrite ?? true) {
      writeCache(cacheKey, response)
    }
    return response
  }

  const targetTranslations = translationCode === 'all' ? detection.codes : [translationCode]

  const translationGroups = await Promise.all(
    targetTranslations.map((code) => runScriptureQuery(code, translationCode === 'all' ? 0 : offset))
  )
  const groups: SearchResult[] = [...translationGroups]

  const shouldIncludeHymns =
    translationCode === 'all'
      ? detection.languages.has('ko')
      : TRANSLATION_LANG_MAP[translationCode] === 'ko'

  if (shouldIncludeHymns) {
    const hymn = await runHymnQuery(translationCode === 'all' ? 0 : offset)
    if (hymn.results.length > 0) {
      groups.push(hymn)
    }
  }

  const response = { groups }
  if (options.allowCacheWrite ?? true) {
    writeCache(cacheKey, response)
  }
  if (!options.skipLog) {
    const resultCount = response.groups.reduce(
      (sum, group) => sum + (Array.isArray(group.results) ? group.results.length : 0),
      0,
    )
    logSearchEvent({
      query,
      translationCode,
      mode,
      resultCount,
      cacheStatus: 'miss',
      durationMs: performance.now() - overallStart,
      languages: Array.from(detection.languages),
    })
  }
  return response
}

async function prewarmCache() {
  try {
    const raw = await fs.readFile(PREWARM_FILE, 'utf-8')
    const config = JSON.parse(raw) as PrewarmConfig

    const scheduled = new Set<string>()
    const tasks: Array<Promise<void>> = []

    const enqueue = (query: string, translation?: string, limit?: number) => {
      const cleaned = query?.trim()
      if (!cleaned) return
      const key = JSON.stringify({ q: cleaned, t: translation ?? 'all' })
      if (scheduled.has(key)) return
      if (scheduled.size >= PREWARM_LIMIT) return
      scheduled.add(key)
      recordCounter('prewarmScheduled')

      const body: SearchBody = {
        query: cleaned,
        translationCode: translation ?? 'all',
        limit: limit ?? (translation === 'all' || !translation ? 5 : 10),
        mode: 'fulltext',
      }

      tasks.push(
        executeSearch(body, { forceRefresh: true, skipLog: true })
          .then(() => {
            recordCounter('prewarmCompleted')
          })
          .catch((err) => {
            console.error('search prewarm failed', cleaned, err)
            recordCounter('prewarmFailed')
          }),
      )
    }

    const take = (list: string[] | undefined, translation?: string, limit?: number) => {
      if (!list) return
      for (const item of list) {
        enqueue(item, translation, limit)
      }
    }

    take(config.verses?.global)
    take(config.verses?.english)
    take(config.verses?.korean)
    take(config.keywords?.global)
    take(config.keywords?.korean)
    take(config.logs?.top_queries)
    take(config.logs?.top_korean)
    take(config.logs?.top_english)

    if (tasks.length > 0) {
      await Promise.allSettled(tasks)
    }
  } catch (err: unknown) {
    if ((err as NodeJS.ErrnoException)?.code !== 'ENOENT') {
      console.error('search prewarm bootstrap error', err)
    }
  }
}

export async function POST(req: NextRequest) {
  try {
    const body = (await req.json()) as SearchBody
    if (!body?.query || body.query.trim().length === 0) {
      return new Response('`query` is required', { status: 400 })
    }

    const data = await executeSearch(body)
    return json(data)
  } catch (err) {
    console.error('search route error', err)
    return new Response('Internal Server Error', { status: 500 })
  }
}

if (process.env.NODE_ENV !== 'test' && !prewarmTriggered) {
  prewarmTriggered = true
  setTimeout(() => {
    void prewarmCache()
  }, 0)
}
