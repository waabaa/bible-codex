#!/usr/bin/env python3
"""Publish search report summary to Supabase (or dry-run)."""

from __future__ import annotations

import argparse
import datetime as dt
import json
import os
from pathlib import Path
from typing import Any, Dict
from urllib import request, error


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Publish search report to Supabase")
    parser.add_argument("summary_json", type=Path, help="Path to summary JSON file")
    parser.add_argument("--metrics", type=Path, help="Optional metrics JSON file")
    parser.add_argument("--report-date", type=str, help="Report date (YYYY-MM-DD). Defaults to latest summary key")
    parser.add_argument("--supabase-url", type=str, default=os.getenv("SUPABASE_URL"))
    parser.add_argument("--supabase-key", type=str, default=os.getenv("SUPABASE_SERVICE_ROLE_KEY"))
    parser.add_argument("--table", type=str, default=os.getenv("SUPABASE_REPORT_TABLE", "search_reports"))
    parser.add_argument("--dry-run", action="store_true", help="Print payload without uploading")
    return parser.parse_args()


def load_json(path: Path) -> Dict[str, Any]:
    return json.loads(path.read_text(encoding="utf-8"))


def normalize_metrics(metrics: Dict[str, Any] | None) -> Dict[str, Any] | None:
    if metrics is None:
        return None
    return metrics.get("metrics", metrics)


def build_payload(summary: Dict[str, Any], metrics: Dict[str, Any] | None, report_date: str | None) -> Dict[str, Any]:
    days = sorted(summary.keys())
    if not days:
        raise ValueError("summary JSON has no day entries")
    chosen_date = report_date or days[-1]
    daily_stats = summary.get(chosen_date)
    if not daily_stats:
        raise ValueError(f"summary JSON does not contain data for {chosen_date}")

    total_requests = daily_stats.get("total", 0)
    cache_hit_rate = daily_stats.get("cacheHitRate", 0.0)
    avg_duration = daily_stats.get("avgDurationMs", 0.0)
    p95_duration = daily_stats.get("p95DurationMs", 0.0)

    now = dt.datetime.now(dt.timezone.utc).isoformat()
    payload = {
        "report_date": chosen_date,
        "generated_at": now,
        "total_requests": total_requests,
        "cache_hit_rate": cache_hit_rate,
        "avg_duration_ms": avg_duration,
        "p95_duration_ms": p95_duration,
        "summary_json": summary,
    }

    normalized_metrics = normalize_metrics(metrics)
    if normalized_metrics is not None:
        payload["metrics_json"] = metrics
        counters = normalized_metrics.get("counters", {})
        latency = normalized_metrics.get("rpcLatency", {})
        payload["supabase_rpc_p90_ms"] = latency.get("p90")
        payload["cache_hits"] = counters.get("cacheHit")
        payload["cache_misses"] = counters.get("cacheMiss")

    return payload


def upload_payload(url: str, key: str, table: str, payload: Dict[str, Any]) -> Dict[str, Any]:
    api = f"{url.rstrip('/')}/rest/v1/{table}"
    data = json.dumps([payload]).encode("utf-8")
    req = request.Request(
        api,
        data=data,
        headers={
            "Content-Type": "application/json",
            "apikey": key,
            "Authorization": f"Bearer {key}",
            "Prefer": "resolution=merge-duplicates,return=representation",
        },
        method="POST",
    )
    try:
        with request.urlopen(req, timeout=30) as resp:
            resp_body = resp.read().decode("utf-8")
            return json.loads(resp_body) if resp_body else {"status": resp.status}
    except error.HTTPError as exc:
        body = exc.read().decode("utf-8", errors="ignore")
        raise RuntimeError(f"Supabase upload failed: {exc.code} {exc.reason} {body}") from exc


def main() -> None:
    args = parse_args()
    summary = load_json(args.summary_json)
    metrics = load_json(args.metrics) if args.metrics else None
    payload = build_payload(summary, metrics, args.report_date)

    if args.dry_run or not args.supabase_url or not args.supabase_key:
        print(json.dumps(payload, indent=2, ensure_ascii=False))
        if not args.supabase_url or not args.supabase_key:
            print("Supabase credentials missing. Use --supabase-url and --supabase-key or set environment variables.")
        return

    result = upload_payload(args.supabase_url, args.supabase_key, args.table, payload)
    print("Upload complete:", result)


if __name__ == "__main__":
    main()
