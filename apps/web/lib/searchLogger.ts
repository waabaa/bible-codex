import crypto from 'crypto'
import fs from 'fs'
import path from 'path'

type CacheStatus = 'hit' | 'miss'

type LogEvent = {
  query: string
  translationCode: string
  mode: string
  resultCount: number
  cacheStatus: CacheStatus
  durationMs: number
  languages: string[]
}

const LOG_DIR = process.env.SEARCH_LOG_DIR

let currentDate: string | null = null
let stream: fs.WriteStream | null = null

function ensureStream(): fs.WriteStream | null {
  if (!LOG_DIR) return null

  const today = new Date().toISOString().slice(0, 10)
  if (currentDate !== today || !stream) {
    if (stream) {
      stream.end()
      stream = null
    }

    const dir = path.resolve(LOG_DIR)
    fs.mkdirSync(dir, { recursive: true })
    const filePath = path.join(dir, `search-${today}.log`)
    stream = fs.createWriteStream(filePath, { flags: 'a' })
    currentDate = today
  }

  return stream
}

export function logSearchEvent(event: LogEvent) {
  const target = ensureStream()
  if (!target) return

  const { query, ...rest } = event
  const queryHash = crypto.createHash('sha256').update(query).digest('hex')
  const payload = {
    timestamp: new Date().toISOString(),
    queryHash,
    queryLength: query.length,
    translationCode: rest.translationCode,
    mode: rest.mode,
    resultCount: rest.resultCount,
    cacheStatus: rest.cacheStatus,
    durationMs: Number(rest.durationMs.toFixed(2)),
    languages: rest.languages,
  }

  target.write(`${JSON.stringify(payload)}\n`)
}

export function closeSearchLogger() {
  if (stream) {
    stream.end()
    stream = null
  }
}
