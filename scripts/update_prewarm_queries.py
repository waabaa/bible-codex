"""Supabase 검색 로그를 이용해 프리워밍 JSON을 갱신하는 스크립트."""

from __future__ import annotations

import json
import os
from pathlib import Path
import re
from typing import Dict, List, Tuple
from urllib.parse import quote_plus

import psycopg


PROJECT_REF = os.environ.get('SUPABASE_PROJECT_REF')
DB_PASSWORD = os.environ.get('SUPABASE_DB_PASSWORD')
POOLER_HOST = os.environ.get('SUPABASE_POOLER_HOST', 'aws-1-ap-northeast-2.pooler.supabase.com')
POOLER_PORT = int(os.environ.get('SUPABASE_POOLER_PORT', '6543'))
TARGET_PATH = Path(__file__).resolve().parents[1] / 'apps/web/data/prewarm-queries.json'
LOOKBACK_DAYS = int(os.environ.get('PREWARM_LOOKBACK_DAYS', '30'))
GLOBAL_LIMIT = int(os.environ.get('PREWARM_GLOBAL_LIMIT', '100'))
LANG_LIMIT = int(os.environ.get('PREWARM_LANG_LIMIT', '30'))

HANGUL_PATTERN = re.compile(r'[\uac00-\ud7a3]')
LATIN_PATTERN = re.compile(r'[A-Za-z]')
HAN_PATTERN = re.compile(r'[\u4E00-\u9FFF]')
KANA_PATTERN = re.compile(r'[\u3040-\u30FF]')


def detect_language(query: str) -> str:
    if HANGUL_PATTERN.search(query):
        return 'korean'
    if KANA_PATTERN.search(query):
        return 'japanese'
    if HAN_PATTERN.search(query):
        return 'chinese'
    if LATIN_PATTERN.search(query):
        return 'english'
    return 'unknown'


def fetch_top_queries(conn: psycopg.Connection) -> List[Tuple[str, int]]:
    with conn.cursor() as cur:
        cur.execute(
            """
            select query, count(*) as cnt
              from public.search_logs
             where created_at >= now() - interval '%s days'
          group by query
          order by cnt desc
             limit %s
            """,
            (LOOKBACK_DAYS, GLOBAL_LIMIT),
        )
        rows = cur.fetchall()
    return [(row[0], row[1]) for row in rows]


def merge_logs(data: Dict[str, object], logs: List[Tuple[str, int]]) -> Dict[str, object]:
    result = dict(data) if data else {}
    lang_buckets: Dict[str, List[str]] = {
        'global': [],
        'korean': [],
        'english': [],
        'japanese': [],
        'chinese': [],
    }

    for query, _count in logs:
        lang = detect_language(query)
        lang_buckets['global'].append(query)
        if lang in lang_buckets and len(lang_buckets[lang]) < LANG_LIMIT:
            lang_buckets[lang].append(query)

    result['logs'] = {
        'top_queries': lang_buckets['global'],
        'top_korean': lang_buckets['korean'],
        'top_english': lang_buckets['english'],
        'top_japanese': lang_buckets['japanese'],
        'top_chinese': lang_buckets['chinese'],
        'lookback_days': LOOKBACK_DAYS,
    }
    return result


def main() -> None:
    if not PROJECT_REF or not DB_PASSWORD:
        raise SystemExit('SUPABASE_PROJECT_REF 및 SUPABASE_DB_PASSWORD 환경 변수가 필요합니다.')

    dsn = (
        f"postgresql://postgres.{PROJECT_REF}:{quote_plus(DB_PASSWORD)}@"
        f"{POOLER_HOST}:{POOLER_PORT}/postgres?sslmode=require"
    )

    with psycopg.connect(dsn) as conn:
        logs = fetch_top_queries(conn)

    if TARGET_PATH.exists():
        existing = json.loads(TARGET_PATH.read_text(encoding='utf-8'))
    else:
        existing = {}

    updated = merge_logs(existing, logs)
    TARGET_PATH.write_text(
        json.dumps(updated, ensure_ascii=False, indent=2, sort_keys=True) + '\n',
        encoding='utf-8',
    )

    print(f"Updated {TARGET_PATH} with {len(logs)} queries (lookback {LOOKBACK_DAYS} days)")


if __name__ == '__main__':
    main()
