#!/usr/bin/env python3
"""translations.json을 기반으로 SQL INSERT 문 생성."""

from __future__ import annotations

import json
from pathlib import Path

DATA_PATH = Path(__file__).resolve().parents[2] / "supabase" / "seeds" / "translations.json"


def main() -> None:
    data = json.loads(DATA_PATH.read_text(encoding="utf-8"))
    print("-- translations seed (generated)\n")
    for row in data:
        print(
            "insert into public.translations (code, language, title, description, copyright_notice)"
            " values (
'{}', '{}', '{}', '{}', '{}')\n"
            "on conflict (code) do update set language = excluded.language, title = excluded.title,"
            " description = excluded.description, copyright_notice = excluded.copyright_notice;".format(
                row["code"].replace("'", "''"),
                row["language"],
                row["title"].replace("'", "''"),
                row["description"].replace("'", "''"),
                row["copyright_notice"].replace("'", "''"),
            )
        )
        print()


if __name__ == "__main__":
    main()
