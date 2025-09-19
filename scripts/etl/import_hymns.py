"""찬송가 데이터를 public.hymns 테이블에 적재"""

from __future__ import annotations

import csv
import os
from collections import defaultdict
from pathlib import Path
from typing import Dict

import psycopg
from urllib.parse import quote_plus

PROJECT_REF = os.environ['SUPABASE_PROJECT_REF']
DB_PASSWORD = os.environ['SUPABASE_DB_PASSWORD']

POOLER_HOST = 'aws-1-ap-northeast-2.pooler.supabase.com'
POOLER_PORT = 6543

ROOT = Path(__file__).resolve().parents[2]
HYMNS_DIR = ROOT / 'bibldoc' / 'H0_HYMN'

idx_path = HYMNS_DIR / 'DATA' / 'HYMNIDX.TXT'
DATA_FILES = sorted((HYMNS_DIR / 'DATA').glob('HYMNDATA*.TXT'))


def read_index() -> Dict[int, Dict[str, str | None]]:
    data: Dict[int, Dict[str, str | None]] = {}
    with idx_path.open('r', encoding='cp949', errors='ignore') as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            parts = [part.strip() for part in line.split(' - ')]
            if len(parts) < 2:
                continue
            number = int(parts[0])
            title = parts[1]
            reference = parts[2] if len(parts) > 2 else None
            category = parts[3] if len(parts) > 3 else None
            data[number] = {
                'title': title,
                'reference': reference,
                'category': category,
            }
    return data


def read_lyrics() -> Dict[int, list[str]]:
    verses: Dict[int, list[str]] = defaultdict(list)
    for path in DATA_FILES:
        with path.open('r', encoding='cp949', errors='ignore') as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    header, lyric = line.split(' ', 1)
                except ValueError:
                    continue
                if ':' not in header:
                    continue
                hymn_str, _ = header.split(':', 1)
                try:
                    number = int(hymn_str)
                except ValueError:
                    continue
                verses[number].append(lyric)
    return verses


def main() -> None:
    meta = read_index()
    lyrics_map = read_lyrics()

    conn = psycopg.connect(
        f"postgresql://postgres.{PROJECT_REF}:{quote_plus(DB_PASSWORD)}@{POOLER_HOST}:{POOLER_PORT}/postgres?sslmode=require"
    )
    with conn, conn.cursor() as cur:
        cur.execute('truncate table public.hymns restart identity cascade;')

        buffer_lines = ['number,title,reference,category,lyrics']
        for number, info in meta.items():
            lyrics_list = lyrics_map.get(number, [])
            lyrics = '\n'.join(lyrics_list) if lyrics_list else ''
            row = [
                str(number),
                (info['title'] or '').replace('"', '""'),
                (info.get('reference') or '').replace('"', '""'),
                (info.get('category') or '').replace('"', '""'),
                lyrics.replace('"', '""'),
            ]
            buffer_lines.append('"' + '","'.join(row) + '"')

        data = '\n'.join(buffer_lines)
        with cur.copy("COPY public.hymns (number, title, reference, category, lyrics) FROM STDIN WITH CSV HEADER") as copy:
            copy.write(data)

        cur.execute(
            "update public.hymns set lyrics_normalized = to_tsvector('simple', coalesce(lyrics,''))"
        )
        cur.execute(
            "update public.hymns set title = coalesce(nullif(trim(title),''), concat('찬송가 ', number))"
        )
    conn.close()
    print(f'Imported {len(meta)} hymns')


if __name__ == '__main__':
    main()
