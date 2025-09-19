import { describe, expect, it } from 'vitest'
import { NextRequest } from 'next/server'
import fs from 'fs'
import path from 'path'

import { POST } from '@/app/api/search/route'
import { isLocalSearchConfigured } from '@/lib/localSearch'

const dbPath = process.env.LOCAL_SQLITE_PATH ?? path.resolve(process.cwd(), '../../local_bible.db')
const skip = !fs.existsSync(dbPath) || !isLocalSearchConfigured()
const maybeDescribe = skip ? describe.skip : describe

maybeDescribe('POST /api/search (local sqlite)', () => {
  it('returns grouped results for Korean query', async () => {
    const body = {
      query: '태초',
      translationCode: 'H1_GAE',
      mode: 'fulltext',
      limit: 5,
    }

    const req = new NextRequest('http://localhost/api/search', {
      method: 'POST',
      body: JSON.stringify(body),
      headers: { 'content-type': 'application/json' },
    })

    const res = await POST(req)
    expect(res.status).toBe(200)
    const payload = await res.json()
    expect(Array.isArray(payload.groups)).toBe(true)
    expect(payload.groups[0].results.length).toBeGreaterThan(0)
  })

  it('supports all translations mode', async () => {
    const req = new NextRequest('http://localhost/api/search', {
      method: 'POST',
      body: JSON.stringify({ query: 'love', translationCode: 'all', limit: 3 }),
      headers: { 'content-type': 'application/json' },
    })

    const res = await POST(req)
    expect(res.status).toBe(200)
    const payload = await res.json()
    expect(payload.groups.length).toBeGreaterThan(1)
  })
})
