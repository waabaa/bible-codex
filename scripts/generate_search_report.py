#!/usr/bin/env python3
"""Generate a Markdown report from search log summaries."""

from __future__ import annotations

import argparse
import datetime as dt
import json
from pathlib import Path
from typing import Any, Dict


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Generate search report")
    parser.add_argument("summary_json", type=Path, help="Path to summary JSON file")
    parser.add_argument("--output", type=Path, required=False, help="Path to write Markdown report")
    parser.add_argument(
        "--title", type=str, default="검색 로그 요약 리포트",
        help="Report title",
    )
    parser.add_argument(
        "--metrics",
        type=Path,
        required=False,
        help="Optional metrics JSON (output of GET /api/metrics/search)",
    )
    return parser.parse_args()


def render_table(rows: list[list[str]]) -> str:
    if not rows:
        return "| (데이터 없음) |\n"
    header = rows[0]
    body = rows[1:]
    alignment = [":-:" for _ in header]
    table_lines = [
        "| " + " | ".join(header) + " |",
        "| " + " | ".join(alignment) + " |",
    ]
    for row in body:
        table_lines.append("| " + " | ".join(row) + " |")
    return "\n".join(table_lines)


def format_metrics(metrics: Dict[str, Any]) -> list[str]:
    lines: list[str] = []
    counters = metrics.get("counters", {})
    latency = metrics.get("rpcLatency", {})
    lines.append("## 메트릭 스냅샷")
    lines.append("")
    lines.append("### 카운터")
    counter_rows = [["항목", "값"]]
    for key in sorted(counters.keys()):
        counter_rows.append([key, str(counters[key])])
    lines.append(render_table(counter_rows))
    lines.append("")

    lines.append("### Supabase RPC 지연 (ms)")
    latency_rows = [["지표", "값"]]
    for field in ("count", "total", "p50", "p90", "p99", "max"):
        value = latency.get(field, 0)
        latency_rows.append([field, str(value)])
    lines.append(render_table(latency_rows))
    lines.append("")
    return lines


def generate_report(data: Dict[str, Any], title: str, metrics: Dict[str, Any] | None = None) -> str:
    lines = [f"# {title}", ""]
    now_utc = dt.datetime.now(dt.timezone.utc)
    lines.append(f"생성 시각: {now_utc.isoformat()}")
    lines.append("")

    if metrics:
        lines.extend(format_metrics(metrics))

    for day in sorted(data.keys()):
        day_data = data[day]
        lines.append(f"## {day}")
        lines.append("")
        lines.append("- 총 요청 수: **{0}**".format(day_data['total']))
        lines.append("- 캐시 히트율: **{0:.2%}**".format(day_data['cacheHitRate']))
        lines.append("- 평균 응답 시간: **{0} ms**".format(day_data['avgDurationMs']))
        lines.append("- 95퍼센타일 응답 시간: **{0} ms**".format(day_data['p95DurationMs']))
        lines.append("")

        lines.append("### 번역본 TOP5")
        translation_rows = [["번역본", "요청 수"]]
        for translation, count in day_data.get('topTranslations', []):
            translation_rows.append([translation, str(count)])
        lines.append(render_table(translation_rows))
        lines.append("")

        lines.append("### 언어 TOP5")
        language_rows = [["언어", "요청 수"]]
        for language, count in day_data.get('topLanguages', []):
            language_rows.append([language, str(count)])
        lines.append(render_table(language_rows))
        lines.append("")

    return "\n".join(lines)


def main() -> None:
    args = parse_args()
    payload = json.loads(args.summary_json.read_text(encoding='utf-8'))
    metrics_data = None
    if args.metrics:
        metrics_payload = json.loads(args.metrics.read_text(encoding='utf-8'))
        metrics_data = metrics_payload.get('metrics', metrics_payload)

    report = generate_report(payload, args.title, metrics_data)
    if args.output:
        args.output.write_text(report, encoding='utf-8')
    else:
        print(report)


if __name__ == '__main__':
    main()
