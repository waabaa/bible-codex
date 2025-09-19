import { NextRequest } from 'next/server'

import { resetMetrics, snapshotMetrics } from '@/lib/searchMetrics'

export async function GET() {
  return Response.json({
    generatedAt: new Date().toISOString(),
    metrics: snapshotMetrics(),
  })
}

export async function POST(req: NextRequest) {
  const body = (await req.json().catch(() => ({}))) as { action?: string; secret?: string }
  if (body.action === 'reset') {
    const resetSecret = process.env.SEARCH_METRIC_RESET_SECRET
    if (resetSecret && resetSecret !== body.secret) {
      return new Response('forbidden', { status: 403 })
    }
    resetMetrics()
    return Response.json({ ok: true })
  }
  return new Response('invalid action', { status: 400 })
}
