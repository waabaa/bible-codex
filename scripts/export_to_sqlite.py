"""Supabase 데이터를 로컬 SQLite DB로 덤프."""

from __future__ import annotations

import os
import sqlite3
from pathlib import Path
from typing import Iterable

import psycopg
from psycopg.rows import dict_row
from urllib.parse import quote_plus

PROJECT_REF = os.environ['SUPABASE_PROJECT_REF']
DB_PASSWORD = os.environ['SUPABASE_DB_PASSWORD']
POOLER_HOST = 'aws-1-ap-northeast-2.pooler.supabase.com'
POOLER_PORT = 6543

ROOT = Path(__file__).resolve().parents[1]
SQLITE_PATH = ROOT / 'local_bible.db'

CHUNK = 5000


def chunk_iter(iterable: Iterable[dict], size: int):
    batch = []
    for row in iterable:
        batch.append(row)
        if len(batch) >= size:
            yield batch
            batch = []
    if batch:
        yield batch


def main() -> None:
    if SQLITE_PATH.exists():
        SQLITE_PATH.unlink()

    sqlite_conn = sqlite3.connect(SQLITE_PATH)
    sqlite_conn.execute('PRAGMA journal_mode=WAL;')
    sqlite_conn.execute('PRAGMA synchronous=OFF;')

    # 스키마 생성
    sqlite_conn.executescript(
        '''
        create table translations (
            id text primary key,
            code text not null,
            language text,
            title text,
            description text,
            copyright_notice text
        );

        create table scriptures (
            id integer primary key,
            translation_code text,
            book text,
            chapter integer,
            verse integer,
            content text,
            is_blank integer default 0
        );
        create index idx_scriptures_translation on scriptures (translation_code, book, chapter, verse);

        create table scripture_variants (
            id integer primary key,
            scripture_id integer,
            translation_code text,
            variant_content text,
            source text
        );

        create table commentaries (
            id integer primary key,
            title text,
            content text,
            source text
        );

        create table glossary_entries (
            id text primary key,
            term text,
            definition text,
            aliases text,
            category text
        );

        create table hymns (
            id integer primary key,
            number integer,
            title text,
            reference text,
            category text,
            lyrics text
        );
        create index idx_hymns_number on hymns(number);
        '''
    )

    conn = psycopg.connect(
        f"postgresql://postgres.{PROJECT_REF}:{quote_plus(DB_PASSWORD)}@{POOLER_HOST}:{POOLER_PORT}/postgres?sslmode=require",
        row_factory=dict_row,
    )

    with conn, conn.cursor() as cur:
        # translations
        cur.execute('select id::text, code, language, title, description, copyright_notice from public.translations')
        sqlite_conn.executemany(
            'insert into translations (id, code, language, title, description, copyright_notice) values (:id, :code, :language, :title, :description, :copyright_notice)',
            cur.fetchall(),
        )

        # scriptures
        cur.execute(
            '''
            select s.id, t.code as translation_code, s.book, s.chapter, s.verse, s.content, s.is_blank
              from public.scriptures s
              join public.translations t on t.id = s.translation_id
             order by s.id
            '''
        )
        for batch in chunk_iter(cur, CHUNK):
            sqlite_conn.executemany(
                'insert into scriptures (id, translation_code, book, chapter, verse, content, is_blank) values (:id, :translation_code, :book, :chapter, :verse, :content, :is_blank)',
                batch,
            )

        # scripture_variants
        cur.execute(
            '''
            select id, scripture_id, translation_code, variant_content, source
              from public.scripture_variants
             order by id
            '''
        )
        sqlite_conn.executemany(
            'insert into scripture_variants (id, scripture_id, translation_code, variant_content, source) values (:id, :scripture_id, :translation_code, :variant_content, :source)',
            cur.fetchall(),
        )

        # commentaries
        cur.execute('select id, title, content, source from public.commentaries order by id')
        sqlite_conn.executemany(
            'insert into commentaries (id, title, content, source) values (:id, :title, :content, :source)',
            cur.fetchall(),
        )

        # glossary
        cur.execute('select id::text, term, definition, aliases, category from public.glossary_entries')
        rows = cur.fetchall()
        for row in rows:
            aliases = row['aliases']
            row['aliases'] = ','.join(aliases) if aliases else None
        sqlite_conn.executemany(
            'insert into glossary_entries (id, term, definition, aliases, category) values (:id, :term, :definition, :aliases, :category)',
            rows,
        )

        # hymns
        cur.execute('select id, number, title, reference, category, lyrics from public.hymns order by number')
        sqlite_conn.executemany(
            'insert into hymns (id, number, title, reference, category, lyrics) values (:id, :number, :title, :reference, :category, :lyrics)',
            cur.fetchall(),
        )

    sqlite_conn.commit()
    sqlite_conn.close()
    conn.close()
    print(f'Exported to {SQLITE_PATH}')


if __name__ == '__main__':
    main()
