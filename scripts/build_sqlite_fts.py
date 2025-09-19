"""SQLite FTS 인덱스 생성"""

from __future__ import annotations

import sqlite3
from pathlib import Path

DB_PATH = Path(__file__).resolve().parents[1] / 'local_bible.db'


def main() -> None:
    conn = sqlite3.connect(DB_PATH)
    conn.execute('PRAGMA journal_mode=WAL;')
    conn.execute('PRAGMA synchronous=OFF;')

    conn.execute('DROP TABLE IF EXISTS scriptures_fts;')
    conn.execute(
        "CREATE VIRTUAL TABLE scriptures_fts USING fts5(translation_code, book, chapter, verse, content, content_rowid='id', tokenize='unicode61')"
    )

    cur = conn.cursor()
    cur.execute('INSERT INTO scriptures_fts (rowid, translation_code, book, chapter, verse, content) SELECT id, translation_code, book, chapter, verse, content FROM scriptures;')
    conn.commit()
    conn.close()
    print('FTS built')


if __name__ == '__main__':
    main()
