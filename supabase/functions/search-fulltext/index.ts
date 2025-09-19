import { createClient } from '@supabase/supabase-js'
import { serve } from 'https://deno.land/std@0.224.0/http/server.ts'

type RequestBody = {
  query: string
  translationCode?: string
  limit?: number
  logResponse?: boolean
}

const supabaseUrl = Deno.env.get('SUPABASE_URL')
const serviceRoleKey = Deno.env.get('SUPABASE_SERVICE_ROLE_KEY')

if (!supabaseUrl || !serviceRoleKey) {
  throw new Error('Missing SUPABASE_URL or SUPABASE_SERVICE_ROLE_KEY environment variables')
}

const supabase = createClient(supabaseUrl, serviceRoleKey, {
  auth: { persistSession: false }
})

serve(async (req) => {
  if (req.method !== 'POST') {
    return new Response('Method Not Allowed', { status: 405 })
  }

  try {
    const body = (await req.json()) as RequestBody
    if (!body?.query || body.query.trim().length === 0) {
      return new Response('`query` is required', { status: 400 })
    }

    const translationCode = body.translationCode ?? 'H1_GAE'
    const limit = body.limit ?? 20

    const { data, error } = await supabase.rpc('search_scriptures', {
      p_query: body.query,
      p_translation_code: translationCode,
      p_limit: limit
    })

    if (error) {
      console.error('search_scriptures error', error)
      return new Response(error.message, { status: 400 })
    }

    if (body.logResponse) {
      await supabase.from('search_logs').insert({
        query: body.query,
        mode: 'fulltext',
        response: data
      })
    }

    return Response.json({
      results: data ?? [],
      translationCode,
      limit
    }, {
      headers: {
        'Cache-Control': 'max-age=30'
      }
    })
  } catch (err) {
    console.error('search-fulltext error', err)
    return new Response('Internal Server Error', { status: 500 })
  }
})
