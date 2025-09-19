#!/usr/bin/env python3
"""Supabase 프로젝트에 성경 데이터 전체를 업로드."""

from __future__ import annotations

import csv
import io
import json
import os
import re
import sys
from pathlib import Path
from urllib.parse import quote_plus

import psycopg

PROJECT_REF = os.environ["SUPABASE_PROJECT_REF"]
DB_PASSWORD = os.environ["SUPABASE_DB_PASSWORD"]
SERVICE_ROLE_KEY = os.environ.get("SUPABASE_SERVICE_ROLE_KEY", "")

ENCODED_PASSWORD = quote_plus(DB_PASSWORD)
CONN_STR = (
    f"postgresql://postgres.{PROJECT_REF}:{ENCODED_PASSWORD}@"
    f"aws-1-ap-northeast-2.pooler.supabase.com:6543/postgres?sslmode=require"
)

# 번역별 언어 코드 매핑
LANG_MAP = {
    "A0_AZER": "az-Latn",
    "A0_AZER_back": "az-Latn",
    "C0_GB": "zh-CN",
    "C1_B5": "zh-TW",
    "E0_NIV": "en-US",
    "E1_KJV": "en-US",
    "E2_NASB": "en-US",
    "E2_NASB_OLD": "en-US",
    "H0_RHV": "ko-KR",
    "H1_GAE": "ko-KR",
    "H2_SAE": "ko-KR",
    "H2_SAENEW": "ko-KR",
    "H3_COGNEW": "ko-KR",
    "H4_FOOTNOTE": "ko-KR",
    "H6_HKJV": "ko-KR",
    "H7_HDB": "ko-KR",
    "H7_HDB_OLD": "ko-KR",
    "J0_KSNKI": "ja-JP",
    "J1_KKUG": "ja-JP",
    "J2_KSNKD": "ja-JP",
    "R0_RUSSIA": "ru-RU",
}

ROOT = Path(__file__).resolve().parents[1]
BIBLDOC = ROOT / "bibldoc"
sys.path.insert(0, str(ROOT))

from scripts.etl import book_order  # type: ignore
from scripts.etl.scripture_parser import load_translation_directory  # type: ignore

SQL_FILES = [
    ROOT / "supabase" / "migrations" / "20250917_init.sql",
    ROOT / "supabase" / "migrations" / "20250917_rls.sql",
    ROOT / "supabase" / "migrations" / "20250917_add_variants.sql",
    ROOT / "supabase" / "migrations" / "20250917_add_variants_rls.sql",
]

TRANSLATIONS_JSON = ROOT / "supabase" / "seeds" / "translations.json"

BLANK_VERSE_MD = ROOT / "docs" / "blank-verses.md"


def apply_sql_files(conn: psycopg.Connection) -> None:
    for sql_file in SQL_FILES:
        sql = sql_file.read_text(encoding="utf-8")
        with conn.cursor() as cur:
            try:
                cur.execute(sql)
            except psycopg.Error as exc:
                conn.rollback()
                print(f"[WARN] {sql_file.name}: {exc}\nSQL을 건너뜁니다.")
                continue
        conn.commit()


def truncate_tables(conn: psycopg.Connection) -> None:
    with conn.cursor() as cur:
        cur.execute("truncate table public.scripture_variants restart identity cascade;")
        cur.execute("truncate table public.scriptures restart identity cascade;")
    conn.commit()


def seed_translations(conn: psycopg.Connection) -> None:
    data = json.loads(TRANSLATIONS_JSON.read_text(encoding="utf-8"))
    with conn.cursor() as cur:
        for row in data:
            cur.execute(
                """
                insert into public.translations (code, language, title, description, copyright_notice)
                values (%(code)s, %(language)s, %(title)s, %(description)s, %(copyright_notice)s)
                on conflict (code) do update set
                    language = excluded.language,
                    title = excluded.title,
                    description = excluded.description,
                    copyright_notice = excluded.copyright_notice,
                    updated_at = now();
                """,
                row,
            )
    conn.commit()


def insert_scripture_rows(
    conn: psycopg.Connection,
    translation_id: int,
    rows: list[dict],
) -> None:
    sql = (
        "COPY public.scriptures"
        " (translation_id, book, chapter, verse, content)"
        " FROM STDIN WITH CSV"
    )
    with conn.cursor() as cur:
        with cur.copy(sql) as copy:
            buffer = io.StringIO()
            writer = csv.writer(buffer)
            for row in rows:
                writer.writerow(
                    [
                        str(translation_id),
                        row["book"],
                        row["chapter"],
                        row["verse"],
                        row["content"] if row["content"] else " ",
                    ]
                )
            copy.write(buffer.getvalue())
    conn.commit()


def mark_blank_verses(conn: psycopg.Connection) -> None:
    text = BLANK_VERSE_MD.read_text(encoding="utf-8")
    match = re.search(r"```json\n(.*)\n````", text, re.S)
    if not match:
        raise RuntimeError("blank verse JSON not found")
    data = json.loads(match.group(1))
    with conn.cursor() as cur:
        for translation, refs in data.items():
            for ref in refs:
                book_index, chapter, verse = map(int, ref.split(":"))
                cur.execute(
                    """
                    update public.scriptures s
                       set is_blank = true,
                           notes = case when notes is null or notes = ''
                                        then 'Blank verse (critical apparatus)'
                                        else notes end
                     where s.translation_id = (
                               select id from public.translations t
                                where t.code = %s
                           )
                       and s.book = %s
                       and s.chapter = %s
                       and s.verse = %s;
                    """,
                    (translation, book_order.by_index()[book_index].name, chapter, verse),
                )
    conn.commit()


def main() -> None:
    conn = psycopg.connect(CONN_STR, autocommit=False)
    try:
        apply_sql_files(conn)
        truncate_tables(conn)
        seed_translations(conn)

        # translations 매핑 확보
        with conn.cursor() as cur:
            cur.execute("select id, code from public.translations")
            mapping = {code: tid for tid, code in cur.fetchall()}

        for directory in sorted(BIBLDOC.iterdir()):
            if not directory.is_dir():
                continue
            if not any(directory.glob("OLD*.TXT")):
                continue
            code = directory.name
            language = LANG_MAP.get(code, "unknown")
            translation_id = mapping.get(code)
            if translation_id is None:
                raise RuntimeError(f"translations 테이블에 {code}가 없습니다. JSON 시드를 확인하세요.")

            print(f"[LOAD] {code} ({language})")
            verse_rows = load_translation_directory(directory, code, language)
            seen = set()
            payload = []
            for row in verse_rows:
                key = (row.book_name, row.chapter, row.verse)
                if key in seen:
                    continue
                seen.add(key)
                payload.append(
                    {
                        "book": row.book_name,
                        "chapter": row.chapter,
                        "verse": row.verse,
                        "content": row.content,
                    }
                )
            insert_scripture_rows(conn, translation_id, payload)

        mark_blank_verses(conn)

        conn.commit()
    finally:
        conn.close()


if __name__ == "__main__":
    main()
