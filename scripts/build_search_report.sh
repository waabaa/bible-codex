#!/usr/bin/env bash
set -euo pipefail

if [ $# -lt 3 ]; then
  echo "Usage: $0 <log_dir> <metrics_endpoint> <output_md> [title]" >&2
  exit 1
fi

LOG_DIR="$1"
METRICS_ENDPOINT="$2"
OUTPUT_MD="$3"
TITLE="${4:-자동 검색 리포트}"

TMP_DIR=$(mktemp -d)
SUMMARY_JSON="$TMP_DIR/summary.json"
METRICS_JSON="$TMP_DIR/metrics.json"

python3 "$(dirname "$0")/summarize_search_logs.py" "$LOG_DIR" > "$SUMMARY_JSON"

curl -sf "$METRICS_ENDPOINT" > "$METRICS_JSON"

python3 "$(dirname "$0")/generate_search_report.py" "$SUMMARY_JSON" \
  --metrics "$METRICS_JSON" --title "$TITLE" --output "$OUTPUT_MD"

rm -rf "$TMP_DIR"
