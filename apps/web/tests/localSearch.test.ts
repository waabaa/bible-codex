import fs from 'fs'
import path from 'path'

import { searchHymnsLocal, searchScripturesLocal } from '@/lib/localSearch'

const dbPath = process.env.LOCAL_SQLITE_PATH ?? path.resolve(process.cwd(), '../../local_bible.db')
const skip = !fs.existsSync(dbPath)
const maybeDescribe = skip ? describe.skip : describe

maybeDescribe('local SQLite search', () => {
  it('searchScripturesLocal returns verses for Korean query', async () => {
    const { rows } = await searchScripturesLocal({
      query: '태초',
      translationCode: 'H1_GAE',
      limit: 5,
      offset: 0,
      primaryKeywords: ['태초'],
      fallbackKeywords: ['태초에'],
    })

    expect(rows.length).toBeGreaterThan(0)
    expect(rows[0]).toHaveProperty('book')
    expect(rows[0]).toHaveProperty('content')
  })

  it('searchHymnsLocal returns hymns for Korean query', async () => {
    const { rows } = await searchHymnsLocal({
      query: '사랑',
      limit: 5,
      offset: 0,
      primaryKeywords: ['사랑'],
      fallbackKeywords: [],
    })

    expect(rows.length).toBeGreaterThan(0)
    expect(rows[0]).toHaveProperty('lyrics')
  })
})
