import { fileURLToPath } from 'url'
import path from 'path'
import fs from 'fs'

process.env.SEARCH_USE_SQLITE = process.env.SEARCH_USE_SQLITE ?? '1'
process.env.NEXT_PUBLIC_SUPABASE_URL = process.env.NEXT_PUBLIC_SUPABASE_URL ?? 'http://localhost'
process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY = process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY ?? 'test-anon-key'
process.env.SUPABASE_SERVICE_ROLE_KEY = process.env.SUPABASE_SERVICE_ROLE_KEY ?? 'test-service-role-key'

if (!process.env.LOCAL_SQLITE_PATH) {
  const __filename = fileURLToPath(import.meta.url)
  const __dirname = path.dirname(__filename)
  const candidates = [
    path.resolve(__dirname, '../../../local_bible.db'),
    path.resolve(__dirname, '../../local_bible.db'),
  ]
  for (const candidate of candidates) {
    if (fs.existsSync(candidate)) {
      process.env.LOCAL_SQLITE_PATH = candidate
      break
    }
  }
}
