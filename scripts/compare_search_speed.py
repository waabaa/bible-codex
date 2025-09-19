"""Supabase vs SQLite 검색 속도 비교 도구."""

from __future__ import annotations

from dataclasses import dataclass
import os
from statistics import mean
import sqlite3
import time
from typing import Sequence
from urllib.parse import quote_plus

import psycopg

PROJECT_REF = os.environ['SUPABASE_PROJECT_REF']
DB_PASSWORD = os.environ['SUPABASE_DB_PASSWORD']
POOLER_HOST = 'aws-1-ap-northeast-2.pooler.supabase.com'
POOLER_PORT = 6543
DB_PATH = 'local_bible.db'

KOREAN_TRANSLATIONS = (
    'H1_GAE',
    'H0_RHV',
    'H2_SAE',
    'H2_SAENEW',
    'H3_COGNEW',
    'H6_HKJV',
    'H7_HDB',
    'H7_HDB_OLD',
)

ENGLISH_TRANSLATIONS = (
    'E0_NIV',
    'E1_KJV',
    'E2_NASB',
    'E2_NASB_OLD',
)


@dataclass
class QueryCase:
    term: str
    translations: Sequence[str]
    primary_translation: str
    limit: int = 20
    warmups: int = 1
    runs: int = 5


QUERY_CASES: Sequence[QueryCase] = (
    QueryCase(term='태초', translations=KOREAN_TRANSLATIONS, primary_translation='H1_GAE'),
    QueryCase(term='사랑', translations=KOREAN_TRANSLATIONS, primary_translation='H1_GAE'),
    QueryCase(term='faith', translations=ENGLISH_TRANSLATIONS, primary_translation='E0_NIV'),
    QueryCase(term='love', translations=ENGLISH_TRANSLATIONS, primary_translation='E0_NIV'),
)


def _make_sqlite_query(term: str) -> str:
    tokens = [token for token in term.strip().split() if token]
    if not tokens:
        return '*'
    return ' '.join(f'{token}*' for token in tokens)


def sqlite_search(conn: sqlite3.Connection, query: str, translations: Sequence[str], limit: int) -> tuple[int, float]:
    placeholders = ','.join('?' for _ in translations)
    sql = (
        'SELECT s.translation_code, s.book, s.chapter, s.verse '
        'FROM scriptures_fts f '
        'JOIN scriptures s ON s.rowid = f.rowid '
        f'WHERE s.translation_code IN ({placeholders}) '
        '  AND scriptures_fts MATCH ? '
        'LIMIT ?'
    )
    params = (*translations, _make_sqlite_query(query), limit)
    start = time.perf_counter()
    conn.execute('PRAGMA case_sensitive_like = OFF')
    rows = conn.execute(sql, params).fetchall()
    elapsed_ms = (time.perf_counter() - start) * 1000
    return len(rows), elapsed_ms


def supabase_search(cur: psycopg.Cursor, query: str, translation: str, limit: int) -> tuple[int, float]:
    start = time.perf_counter()
    cur.execute(
        'select book, chapter, verse, content '
        'from public.search_scriptures(%s,%s,%s,%s)',
        (query, translation, limit, 0),
    )
    rows = cur.fetchall()
    elapsed_ms = (time.perf_counter() - start) * 1000
    return len(rows), elapsed_ms


def _divider() -> None:
    print('-' * 72)


def benchmark(case: QueryCase, conn: sqlite3.Connection, cur: psycopg.Cursor) -> None:
    _divider()
    print(
        f"질의: '{case.term}' | SQLite 번역본 {len(case.translations)}개 | Supabase 대표 {case.primary_translation}"
    )

    for _ in range(case.warmups):
        sqlite_search(conn, case.term, case.translations, case.limit)
        supabase_search(cur, case.term, case.primary_translation, case.limit)

    sqlite_times: list[float] = []
    sqlite_counts: list[int] = []
    for _ in range(case.runs):
        count, elapsed = sqlite_search(conn, case.term, case.translations, case.limit)
        sqlite_counts.append(count)
        sqlite_times.append(elapsed)
    print(
        f"SQLite   평균 {mean(sqlite_times):6.2f} ms | 최소 {min(sqlite_times):6.2f} ms | 결과 {sqlite_counts[-1]}건"
    )

    sup_times: list[float] = []
    sup_counts: list[int] = []
    for _ in range(case.runs):
        count, elapsed = supabase_search(cur, case.term, case.primary_translation, case.limit)
        sup_counts.append(count)
        sup_times.append(elapsed)
    print(
        f"Supabase 평균 {mean(sup_times):6.2f} ms | 최소 {min(sup_times):6.2f} ms | 결과 {sup_counts[-1]}건"
    )


def main() -> None:
    sqlite_conn = sqlite3.connect(DB_PATH)
    sqlite_conn.row_factory = sqlite3.Row

    dsn = (
        f"postgresql://postgres.{PROJECT_REF}:{quote_plus(DB_PASSWORD)}@"
        f"{POOLER_HOST}:{POOLER_PORT}/postgres?sslmode=require"
    )
    with psycopg.connect(dsn, autocommit=True) as sup_conn:
        with sup_conn.cursor() as cur:
            for case in QUERY_CASES:
                benchmark(case, sqlite_conn, cur)

    _divider()
    sqlite_conn.close()


if __name__ == '__main__':
    main()
