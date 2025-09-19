import { createClient } from '@supabase/supabase-js'
import { serve } from 'https://deno.land/std@0.224.0/http/server.ts'

type RequestBody = {
  query: string
  translationCode?: string
  limit?: number
  offset?: number
  logResponse?: boolean
}

const supabaseUrl = Deno.env.get('SUPABASE_URL')
const serviceRoleKey = Deno.env.get('SUPABASE_SERVICE_ROLE_KEY')
const openAIApiKey = Deno.env.get('OPENAI_API_KEY')

if (!supabaseUrl || !serviceRoleKey) {
  throw new Error('Missing SUPABASE_URL or SUPABASE_SERVICE_ROLE_KEY environment variables')
}
if (!openAIApiKey) {
  throw new Error('Missing OPENAI_API_KEY environment variable')
}

const supabase = createClient(supabaseUrl, serviceRoleKey, {
  auth: { persistSession: false }
})

async function createEmbedding(input: string): Promise<number[]> {
  const response = await fetch('https://api.openai.com/v1/embeddings', {
    method: 'POST',
    headers: {
      'Content-Type': 'application/json',
      Authorization: `Bearer ${openAIApiKey}`
    },
    body: JSON.stringify({
      model: 'text-embedding-3-large',
      input
    })
  })

  if (!response.ok) {
    const errText = await response.text()
    throw new Error(`OpenAI error: ${response.status} ${errText}`)
  }
  const json = (await response.json()) as { data: Array<{ embedding: number[] }> }
  const embedding = json?.data?.[0]?.embedding
  if (!embedding) throw new Error('Embedding not returned')
  return embedding
}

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
    const offset = body.offset ?? 0

    const embedding = await createEmbedding(body.query)

    const { data, error } = await supabase.rpc('search_semantic', {
      p_translation_code: translationCode,
      p_query_embedding: embedding,
      p_limit: limit,
      p_offset: offset
    })

    if (error) {
      console.error('search_semantic error', error)
      return new Response(error.message, { status: 400 })
    }

    if (body.logResponse) {
      await supabase.from('search_logs').insert({
        query: body.query,
        mode: 'semantic',
        response: data
      })
    }

    return Response.json({
      results: data ?? [],
      translationCode,
      translationTitle: data?.[0]?.translation_title,
      limit
    }, {
      headers: {
        'Cache-Control': 'max-age=30'
      }
    })
  } catch (err) {
    console.error('search-semantic error', err)
    return new Response('Internal Server Error', { status: 500 })
  }
})
