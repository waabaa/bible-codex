type CounterKey =
  | 'cacheHit'
  | 'cacheMiss'
  | 'prewarmScheduled'
  | 'prewarmCompleted'
  | 'prewarmFailed'
  | 'rpcCall'
  | 'rpcError'

type HistogramKey = 'rpcLatency'

type MetricState = {
  counters: Record<CounterKey, number>
  histograms: Record<HistogramKey, number[]>
}

const state: MetricState = {
  counters: {
    cacheHit: 0,
    cacheMiss: 0,
    prewarmScheduled: 0,
    prewarmCompleted: 0,
    prewarmFailed: 0,
    rpcCall: 0,
    rpcError: 0,
  },
  histograms: {
    rpcLatency: [],
  },
}

export function recordCounter(key: CounterKey, delta = 1) {
  state.counters[key] += delta
}

export function recordLatency(key: HistogramKey, valueMs: number) {
  if (Number.isFinite(valueMs)) {
    state.histograms[key].push(valueMs)
    if (state.histograms[key].length > 5000) {
      state.histograms[key].shift()
    }
  }
}

export function snapshotMetrics() {
  const rpcSamples = state.histograms.rpcLatency
  const sorted = [...rpcSamples].sort((a, b) => a - b)
  const total = sorted.reduce((acc, value) => acc + value, 0)
  const percentile = (p: number) => {
    if (!sorted.length) return 0
    const idx = Math.min(sorted.length - 1, Math.floor(p * (sorted.length - 1)))
    return Number(sorted[idx].toFixed(2))
  }

  return {
    counters: { ...state.counters },
    rpcLatency: {
      count: sorted.length,
      total: Number(total.toFixed(2)),
      p50: percentile(0.5),
      p90: percentile(0.9),
      p99: percentile(0.99),
      max: sorted.length ? Number(sorted[sorted.length - 1].toFixed(2)) : 0,
    },
  }
}

export function resetMetrics() {
  Object.keys(state.counters).forEach((key) => {
    state.counters[key as CounterKey] = 0
  })
  state.histograms.rpcLatency.length = 0
}
