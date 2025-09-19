import fs from 'fs'
import path from 'path'

import sqlite3 from 'sqlite3'

sqlite3.verbose()

type ScriptureRecord = {
  translation_code: string
  book: string
  chapter: number
  verse: number
  content: string
  score: number
}

type ScriptureRow = {
  translation_code: string
  book: string
  chapter: number
  verse: number
  content: string
  rank: number
}

type HymnRecord = {
  number: number
  title: string
  reference?: string | null
  lyrics: string
}

type ScriptureSearchParams = {
  query: string
  translationCode: string
  limit: number
  offset: number
  primaryKeywords: string[]
  fallbackKeywords: string[]
}

type HymnSearchParams = {
  query: string
  limit: number
  offset: number
  primaryKeywords: string[]
  fallbackKeywords: string[]
}

let dbPromise: Promise<sqlite3.Database | null> | null = null

function resolveDbPath(): string | null {
  if (process.env.LOCAL_SQLITE_PATH) return process.env.LOCAL_SQLITE_PATH
  const candidates = [
    path.resolve(process.cwd(), '../../local_bible.db'),
    path.resolve(process.cwd(), '../local_bible.db'),
    path.resolve(process.cwd(), 'local_bible.db'),
  ]
  for (const candidate of candidates) {
    if (fs.existsSync(candidate)) return candidate
  }
  return null
}

export function isLocalSearchConfigured(): boolean {
  return resolveDbPath() !== null
}

async function getDatabase(): Promise<sqlite3.Database | null> {
  if (dbPromise) return dbPromise
  const dbPath = resolveDbPath()
  if (!dbPath) {
    dbPromise = Promise.resolve(null)
    return dbPromise
  }
  dbPromise = new Promise((resolve) => {
    const db = new sqlite3.Database(dbPath, sqlite3.OPEN_READONLY, (err) => {
      if (err) {
        console.error('Failed to open local SQLite DB', err)
        resolve(null)
      } else {
        resolve(db)
      }
    })
  })
  return dbPromise
}

function runAll<T = unknown>(db: sqlite3.Database, sql: string, params: unknown[]): Promise<T[]> {
  return new Promise((resolve, reject) => {
    db.all(sql, params, (err, rows) => {
      if (err) reject(err)
      else resolve(rows as T[])
    })
  })
}

function sanitizeKeyword(keyword: string): string {
  return keyword.replace(/[\"']/g, '').trim()
}

function buildFtsQuery(keywords: string[]): string | null {
  const parts = keywords
    .map(sanitizeKeyword)
    .filter(Boolean)
    .map((token) => `"${token}*"`)
  if (!parts.length) return null
  return parts.join(' ')
}

function buildLikeConditions(keywords: string[]): { sql: string; params: string[] } {
  const cleaned = keywords.map(sanitizeKeyword).filter(Boolean)
  const terms = cleaned.length ? cleaned : ['']
  const conditions: string[] = []
  const params: string[] = []
  terms.forEach((term) => {
    const pattern = `%${term || keywords.join(' ')}%`
    conditions.push('(s.content LIKE ? )')
    params.push(pattern)
  })
  return { sql: conditions.join(' OR '), params }
}

function buildHymnConditions(keywords: string[]): { sql: string; params: string[] } {
  const cleaned = keywords.map(sanitizeKeyword).filter(Boolean)
  const terms = cleaned.length ? cleaned : ['']
  const conditions: string[] = []
  const params: string[] = []
  terms.forEach((term) => {
    const pattern = `%${term || keywords.join(' ')}%`
    conditions.push('(lyrics LIKE ? OR title LIKE ?)')
    params.push(pattern, pattern)
  })
  return { sql: conditions.join(' OR '), params }
}

export async function searchScripturesLocal({
  query,
  translationCode,
  limit,
  offset,
  primaryKeywords,
  fallbackKeywords,
}: ScriptureSearchParams): Promise<{ rows: ScriptureRow[]; usedFallback: boolean }> {
  const db = await getDatabase()
  if (!db) {
    throw new Error('Local SQLite database is not available')
  }

  const primaryFts = buildFtsQuery(primaryKeywords.length ? primaryKeywords : [query])
  const fallbackFts = buildFtsQuery(fallbackKeywords)

  const ftsSql = `
    SELECT s.translation_code,
           s.book,
           s.chapter,
           s.verse,
           s.content,
           bm25(scriptures_fts) AS score
      FROM scriptures_fts
      JOIN scriptures s ON s.rowid = scriptures_fts.rowid
     WHERE s.translation_code = ?
       AND scriptures_fts MATCH ?
     ORDER BY score ASC
     LIMIT ? OFFSET ?
  `

  let records: ScriptureRecord[] = []
  let usedFallback = false

  if (primaryFts) {
    records = await runAll<ScriptureRecord>(db, ftsSql, [translationCode, primaryFts, limit, offset])
  }

  if ((!records || records.length === 0) && fallbackFts) {
    records = await runAll<ScriptureRecord>(db, ftsSql, [translationCode, fallbackFts, limit, offset])
    usedFallback = records.length > 0
  }

  if (!records || records.length === 0) {
    const likeSource = fallbackKeywords.length ? fallbackKeywords : primaryKeywords.length ? primaryKeywords : [query]
    const { sql, params } = buildLikeConditions(likeSource)
    const likeQuery = `
      SELECT s.translation_code,
             s.book,
             s.chapter,
             s.verse,
             s.content,
             1.0 AS score
        FROM scriptures s
       WHERE s.translation_code = ?
         AND (${sql})
       ORDER BY s.book, s.chapter, s.verse
       LIMIT ? OFFSET ?
    `
    records = await runAll<ScriptureRecord>(db, likeQuery, [translationCode, ...params, limit, offset])
  }

  const rows: ScriptureRow[] = (records ?? []).map((record) => ({
    translation_code: record.translation_code,
    book: record.book,
    chapter: record.chapter,
    verse: record.verse,
    content: record.content,
    rank: Number((1 / (1 + record.score)).toFixed(6)),
  }))

  return { rows, usedFallback }
}

export async function searchHymnsLocal({
  query,
  limit,
  offset,
  primaryKeywords,
  fallbackKeywords,
}: HymnSearchParams): Promise<{ rows: HymnRecord[]; usedFallback: boolean }> {
  const db = await getDatabase()
  if (!db) {
    throw new Error('Local SQLite database is not available')
  }

  const primary = buildHymnConditions(primaryKeywords.length ? primaryKeywords : [query])
  const primarySql = `
    SELECT number, title, reference, lyrics
      FROM hymns
     WHERE ${primary.sql}
     LIMIT ? OFFSET ?
  `
  let rows = await runAll<HymnRecord>(db, primarySql, [...primary.params, limit, offset])
  let usedFallback = false

  if ((!rows || rows.length === 0) && fallbackKeywords.length) {
    const fallback = buildHymnConditions(fallbackKeywords)
    const fallbackSql = `
      SELECT number, title, reference, lyrics
        FROM hymns
       WHERE ${fallback.sql}
       LIMIT ? OFFSET ?
    `
    rows = await runAll<HymnRecord>(db, fallbackSql, [...fallback.params, limit, offset])
    usedFallback = rows.length > 0
  }

  if (!rows || rows.length === 0) {
    const wildcard = `%${query}%`
    const fallbackSql = `
      SELECT number, title, reference, lyrics
        FROM hymns
       WHERE lyrics LIKE ? OR title LIKE ?
       LIMIT ? OFFSET ?
    `
    rows = await runAll<HymnRecord>(db, fallbackSql, [wildcard, wildcard, limit, offset])
  }

  return { rows: rows ?? [], usedFallback }
}
