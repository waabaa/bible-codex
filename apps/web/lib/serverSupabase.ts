import { createClient } from '@supabase/supabase-js'

const localOnly = process.env.SEARCH_USE_SQLITE === '1'
const supabaseUrl = process.env.NEXT_PUBLIC_SUPABASE_URL
const supabaseAnonKey = process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY
const supabaseServiceRoleKey = process.env.SUPABASE_SERVICE_ROLE_KEY

function createStubClient(name: string) {
  return new Proxy(
    {},
    {
      get() {
        throw new Error(`${name} is not configured. Set environment variables or disable SEARCH_USE_SQLITE.`)
      },
    },
  ) as any
}

export const supabaseAdmin =
  supabaseUrl && supabaseServiceRoleKey
    ? createClient(supabaseUrl, supabaseServiceRoleKey, {
        auth: { persistSession: false },
      })
    : localOnly
      ? createStubClient('supabaseAdmin')
      : (() => {
          throw new Error('Supabase admin client is not configured (missing NEXT_PUBLIC_SUPABASE_URL or SUPABASE_SERVICE_ROLE_KEY).')
        })()

export const supabaseAnon =
  supabaseUrl && supabaseAnonKey
    ? createClient(supabaseUrl, supabaseAnonKey, {
        auth: { persistSession: false },
      })
    : localOnly
      ? createStubClient('supabaseAnon')
      : (() => {
          throw new Error('Supabase anon client is not configured (missing NEXT_PUBLIC_SUPABASE_URL or NEXT_PUBLIC_SUPABASE_ANON_KEY).')
        })()
