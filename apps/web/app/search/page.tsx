'use client'

import { useState } from 'react'
import {
  TRANSLATIONS,
  TRANSLATION_MAP,
  BOOK_LABELS,
} from '@/lib/translations'

const TRANSLATION_OPTIONS = [
  { code: 'all', label: '전체' },
  ...TRANSLATIONS.map(({ code, label }) => ({ code, label })),
]

const INITIAL_LIMIT_ALL = 5
const PAGE_SIZE = 10

const escapeRegex = (str: string) => str.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')

function highlightText(text: string, keywords: string[]) {
  if (!keywords?.length) return text
  const usable = keywords.filter(Boolean)
  if (!usable.length) return text
  const pattern = new RegExp(`(${usable.map(escapeRegex).join('|')})`, 'gi')
  const parts = text.split(pattern)
  return parts.map((part, idx) =>
    idx % 2 === 1 ? (
      <mark key={`highlight-${idx}`} style={{ backgroundColor: '#fef08a' }}>
        {part}
      </mark>
    ) : (
      <span key={`text-${idx}`}>{part}</span>
    )
  )
}

interface SearchGroup {
  translationCode: string
  translationTitle?: string
  results: any[]
  hasMore: boolean
  offset: number
  keywords?: string[]
}

export default function SearchPage() {
  const [query, setQuery] = useState('태초')
  const [translationCode, setTranslationCode] = useState<string>('all')
  const [mode, setMode] = useState<'fulltext' | 'semantic'>('fulltext')
  const [loading, setLoading] = useState(false)
  const [groups, setGroups] = useState<SearchGroup[]>([])
  const [error, setError] = useState<string | null>(null)

  const fetchGroups = async (payload: Record<string, unknown>) => {
    const res = await fetch('/api/search', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(payload),
    })
    if (!res.ok) {
      const message = await res.text()
      throw new Error(message || '검색 실패')
    }
    const json = (await res.json()) as { groups: SearchGroup[] }
    return json.groups ?? []
  }

  const handleSubmit = async (evt: React.FormEvent<HTMLFormElement>) => {
    evt.preventDefault()
    setLoading(true)
    setError(null)
    setGroups([])
    try {
      const limit = translationCode === 'all' ? INITIAL_LIMIT_ALL : PAGE_SIZE
      const nextGroups = await fetchGroups({
        query,
        translationCode,
        mode,
        limit,
      })
      setGroups(nextGroups)
    } catch (err) {
      setError(err instanceof Error ? err.message : '검색 중 오류가 발생했습니다.')
    } finally {
      setLoading(false)
    }
  }

  const handleLoadMore = async (code: string) => {
    const group = groups.find((g) => g.translationCode === code)
    if (!group || !group.hasMore || loading) return
    setLoading(true)
    setError(null)
    try {
      const nextGroups = await fetchGroups({
        query,
        translationCode: code,
        mode,
        offset: group.offset,
        limit: PAGE_SIZE,
      })
      if (!nextGroups.length) return
      const nextGroup = nextGroups[0]
      setGroups((prev) =>
        prev.map((g) =>
          g.translationCode === code
            ? {
                ...g,
                results: [...g.results, ...nextGroup.results],
                hasMore: nextGroup.hasMore,
                offset: nextGroup.offset,
              }
            : g,
        ),
      )
    } catch (err) {
      setError(err instanceof Error ? err.message : '추가 로드 중 오류가 발생했습니다.')
    } finally {
      setLoading(false)
    }
  }

  const displayGroups = translationCode === 'all' ? groups : groups.slice(0, 1)

  return (
    <main style={{ padding: '3rem', maxWidth: 960, margin: '0 auto' }}>
      <h1 style={{ fontSize: '2rem', marginBottom: '1.5rem' }}>성경 검색 테스트</h1>
      <form onSubmit={handleSubmit} style={{ display: 'grid', gap: '1rem', marginBottom: '2rem' }}>
        <label style={{ display: 'grid', gap: '.5rem' }}>
          <span>검색어</span>
          <input
            value={query}
            onChange={(evt) => setQuery(evt.target.value)}
            placeholder="예) 예수의 기적"
            style={{ padding: '.75rem', fontSize: '1rem' }}
            required
          />
        </label>
        <label style={{ display: 'grid', gap: '.5rem' }}>
          <span>번역본</span>
          <select
            value={translationCode}
            onChange={(evt) => setTranslationCode(evt.target.value)}
            style={{ padding: '.6rem', fontSize: '1rem' }}
          >
            {TRANSLATION_OPTIONS.map((item) => (
              <option key={item.code} value={item.code}>
                {item.label} ({item.code})
              </option>
            ))}
          </select>
        </label>
        <div style={{ display: 'flex', gap: '1rem' }}>
          <label style={{ display: 'flex', alignItems: 'center', gap: '.4rem' }}>
            <input
              type="radio"
              name="mode"
              value="fulltext"
              checked={mode === 'fulltext'}
              onChange={() => setMode('fulltext')}
            />
            전문 검색
          </label>
          <label style={{ display: 'flex', alignItems: 'center', gap: '.4rem' }}>
            <input
              type="radio"
              name="mode"
              value="semantic"
              checked={mode === 'semantic'}
              onChange={() => setMode('semantic')}
            />
            의미 검색 (임베딩)
          </label>
        </div>
        <button
          type="submit"
          disabled={loading}
          style={{ padding: '.8rem 1.4rem', fontSize: '1rem', background: '#2563eb', color: '#fff', border: 'none', borderRadius: '.5rem' }}
        >
          {loading ? '검색 중...' : '검색'}
        </button>
      </form>
      {error && <p style={{ color: 'crimson', marginBottom: '1rem' }}>{error}</p>}
      <section style={{ display: 'grid', gap: '1.5rem' }}>
        {displayGroups.length === 0 && !loading && <p>검색 결과가 없습니다.</p>}
        {displayGroups.map((group) => {
          const translationName =
            group.translationTitle ?? TRANSLATION_MAP[group.translationCode] ?? group.translationCode
          const keywords = group.keywords && group.keywords.length ? group.keywords : [query]
          return (
            <article key={group.translationCode} style={{ padding: '1rem', borderRadius: '.75rem', background: '#fff', boxShadow: '0 4px 16px rgba(15,23,42,0.08)' }}>
              <header style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '.75rem' }}>
                <h2 style={{ margin: 0, fontSize: '1.25rem' }}>{translationName}</h2>
                {group.hasMore && (
                  <button
                    type="button"
                    onClick={() => handleLoadMore(group.translationCode)}
                    style={{ border: 'none', background: 'transparent', color: '#2563eb', cursor: 'pointer' }}
                  >
                    더보기
                  </button>
                )}
              </header>
              {group.results.length === 0 ? (
                <p style={{ color: '#64748b' }}>검색 결과가 없습니다.</p>
              ) : (
                <div style={{ display: 'grid', gap: '.9rem' }}>
                  {group.translationCode === 'HYMNS'
                    ? group.results.map((item: any, idx: number) => (
                        <div key={`hymn-${item.number}-${idx}`} style={{ padding: '0.75rem', borderRadius: '.65rem', background: '#f8fafc' }}>
                          <h3 style={{ margin: '0 0 .5rem', fontSize: '1.05rem' }}>
                            찬송가 {item.number} | {item.title}
                          </h3>
                          {item.reference && <small style={{ display: 'block', marginBottom: '.3rem', color: '#475569' }}>{item.reference}</small>}
                          <div style={{ margin: 0, whiteSpace: 'pre-wrap', lineHeight: 1.6 }}>
                            {(item.lyrics || '').split('\n').map((line: string, lineIdx: number, arr: string[]) => (
                              <span key={`line-${lineIdx}`}>
                                {highlightText(line, keywords)}
                                {lineIdx !== arr.length - 1 && <br />}
                              </span>
                            ))}
                          </div>
                        </div>
                      ))
                    : group.results.map((item: any, idx: number) => {
                        const displayBook = BOOK_LABELS[item.book] ?? item.book
                        return (
                          <div key={`${group.translationCode}-${item.book}-${item.chapter}-${item.verse}-${idx}`} style={{ padding: '0.75rem', borderRadius: '.65rem', background: '#f8fafc' }}>
                            <h3 style={{ margin: '0 0 .5rem', fontSize: '1.05rem' }}>
                              {displayBook} {item.chapter}:{item.verse}
                            </h3>
                            <p style={{ margin: 0, lineHeight: 1.6 }}>{highlightText(item.content ?? '', keywords)}</p>
                            {item.rank && <small style={{ display: 'block', marginTop: '.4rem', color: '#64748b' }}>rank: {Number(item.rank).toFixed(3)}</small>}
                            {item.similarity && <small style={{ display: 'block', marginTop: '.4rem', color: '#64748b' }}>similarity: {Number(item.similarity).toFixed(3)}</small>}
                          </div>
                        )
                      })}
                </div>
              )}
            </article>
          )
        })}
      </section>
    </main>
  )
}
