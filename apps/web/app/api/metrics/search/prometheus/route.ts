import { NextRequest } from 'next/server'

import { snapshotMetrics } from '@/lib/searchMetrics'

function formatPrometheus() {
  const { counters, rpcLatency } = snapshotMetrics()
  const lines: string[] = []

  lines.push('# TYPE faithhub_search_cache_hits counter')
  lines.push(`faithhub_search_cache_hits ${counters.cacheHit}`)
  lines.push('# TYPE faithhub_search_cache_misses counter')
  lines.push(`faithhub_search_cache_misses ${counters.cacheMiss}`)
  lines.push('# TYPE faithhub_search_prewarm_scheduled counter')
  lines.push(`faithhub_search_prewarm_scheduled ${counters.prewarmScheduled}`)
  lines.push('# TYPE faithhub_search_prewarm_completed counter')
  lines.push(`faithhub_search_prewarm_completed ${counters.prewarmCompleted}`)
  lines.push('# TYPE faithhub_search_prewarm_failed counter')
  lines.push(`faithhub_search_prewarm_failed ${counters.prewarmFailed}`)
  lines.push('# TYPE faithhub_search_rpc_calls counter')
  lines.push(`faithhub_search_rpc_calls ${counters.rpcCall}`)
  lines.push('# TYPE faithhub_search_rpc_errors counter')
  lines.push(`faithhub_search_rpc_errors ${counters.rpcError}`)

  lines.push('# TYPE faithhub_search_rpc_latency summary')
  lines.push(`faithhub_search_rpc_latency{quantile="0.5"} ${rpcLatency.p50}`)
  lines.push(`faithhub_search_rpc_latency{quantile="0.9"} ${rpcLatency.p90}`)
  lines.push(`faithhub_search_rpc_latency{quantile="0.99"} ${rpcLatency.p99}`)
  lines.push(`faithhub_search_rpc_latency_sum ${rpcLatency.total}`)
  lines.push(`faithhub_search_rpc_latency_count ${rpcLatency.count}`)

  lines.push('# TYPE faithhub_search_rpc_latency_max gauge')
  lines.push(`faithhub_search_rpc_latency_max ${rpcLatency.max}`)

  return lines.join('\n') + '\n'
}

export async function GET(_req: NextRequest) {
  const body = formatPrometheus()
  return new Response(body, {
    headers: {
      'Content-Type': 'text/plain; version=0.0.4; charset=utf-8',
    },
  })
}
