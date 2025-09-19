#!/usr/bin/env python3
"""Aggregate search logs (JSON Lines) into daily summaries."""

from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Dict, List


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Summarize search logs")
    parser.add_argument(
        "log_dir",
        type=Path,
        help="Directory that contains search-YYYY-MM-DD.log files",
    )
    parser.add_argument(
        "--limit",
        type=int,
        default=7,
        help="Number of most recent days to include (default: 7)",
    )
    return parser.parse_args()


def summarize_file(path: Path) -> Dict[str, object]:
    total = 0
    hits = 0
    duration_sum = 0.0
    durations: List[float] = []
    by_translation: Dict[str, int] = {}
    by_language: Dict[str, int] = {}
    with path.open('r', encoding='utf-8') as fp:
        for line in fp:
            line = line.strip()
            if not line:
                continue
            try:
                payload = json.loads(line)
            except json.JSONDecodeError:
                continue
            total += 1
            if payload.get('cacheStatus') == 'hit':
                hits += 1
            duration = float(payload.get('durationMs', 0.0))
            duration_sum += duration
            durations.append(duration)
            translation = payload.get('translationCode', 'unknown')
            by_translation[translation] = by_translation.get(translation, 0) + 1
            for lang in payload.get('languages', []) or []:
                by_language[lang] = by_language.get(lang, 0) + 1

    if total == 0:
        return {
            'total': 0,
            'cacheHitRate': 0.0,
            'avgDurationMs': 0.0,
            'p95DurationMs': 0.0,
            'topTranslations': [],
            'topLanguages': [],
        }

    durations.sort()
    p95 = durations[int(0.95 * (len(durations) - 1))]
    return {
        'total': total,
        'cacheHitRate': round(hits / total, 4),
        'avgDurationMs': round(duration_sum / total, 2),
        'p95DurationMs': round(p95, 2),
        'topTranslations': sorted(by_translation.items(), key=lambda x: x[1], reverse=True)[:5],
        'topLanguages': sorted(by_language.items(), key=lambda x: x[1], reverse=True)[:5],
    }


def main() -> None:
    args = parse_args()
    files = sorted(args.log_dir.glob('search-*.log'))
    if args.limit:
        files = files[-args.limit :]

    results = {}
    for file in files:
        key = file.stem.replace('search-', '')
        results[key] = summarize_file(file)

    print(json.dumps(results, indent=2, ensure_ascii=False))


if __name__ == '__main__':
    main()
