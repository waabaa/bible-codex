#!/usr/bin/env node

const endpoint = process.env.METRICS_ENDPOINT ?? 'http://localhost:3000/api/metrics/search'

function parseArgs(argv) {
  const args = { reset: false, secret: process.env.SEARCH_METRIC_RESET_SECRET }
  for (let i = 2; i < argv.length; i += 1) {
    const token = argv[i]
    if (token === '--reset') {
      args.reset = true
      if (argv[i + 1] && !argv[i + 1].startsWith('--')) {
        args.secret = argv[i + 1]
        i += 1
      }
    } else if (token === '--secret' && argv[i + 1]) {
      args.secret = argv[i + 1]
      i += 1
    }
  }
  return args
}

async function getMetrics() {
  const res = await fetch(endpoint)
  if (!res.ok) {
    throw new Error(`GET ${endpoint} failed: ${res.status} ${res.statusText}`)
  }
  return res.json()
}

async function resetMetrics(secret) {
  const res = await fetch(endpoint, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ action: 'reset', secret }),
  })
  if (!res.ok) {
    const text = await res.text()
    throw new Error(`POST reset failed: ${res.status} ${res.statusText} ${text}`)
  }
  return res.json()
}

function printMetrics(payload) {
  const { generatedAt, metrics } = payload
  const lines = []
  lines.push(`generatedAt: ${generatedAt}`)
  lines.push('counters:')
  Object.entries(metrics.counters).forEach(([key, value]) => {
    lines.push(`  ${key.padEnd(16)} ${value}`)
  })
  const rpc = metrics.rpcLatency
  lines.push('rpcLatency:')
  lines.push(`  count: ${rpc.count}`)
  lines.push(`  p50:   ${rpc.p50} ms`)
  lines.push(`  p90:   ${rpc.p90} ms`)
  lines.push(`  p99:   ${rpc.p99} ms`)
  lines.push(`  max:   ${rpc.max} ms`)
  console.log(lines.join('\n'))
}

async function main() {
  const args = parseArgs(process.argv)
  if (args.reset) {
    const response = await resetMetrics(args.secret)
    console.log('Reset response:', response)
  }
  const metrics = await getMetrics()
  printMetrics(metrics)
}

main().catch((err) => {
  console.error(err)
  process.exitCode = 1
})
