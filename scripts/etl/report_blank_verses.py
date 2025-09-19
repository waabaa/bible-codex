#!/usr/bin/env python3
"""빈 절 및 특이 절을 추출하는 리포트."""

from __future__ import annotations

import json
import sys
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, Iterable, List, Optional

if __package__ is None or __package__ == "":  # pragma: no cover
    sys.path.append(str(Path(__file__).resolve().parents[2]))
    from scripts.etl.scripture_parser import iter_verse_rows
    from scripts.etl.encoding import decode_bytes
else:  # pragma: no cover
    from .scripture_parser import iter_verse_rows

ENCODING_HINTS: Dict[str, List[str]] = {
    "A0_AZER": ["latin-1"],
    "A0_AZER_back": ["latin-1"],
    "C0_GB": ["gb18030", "gb2312"],
    "C1_B5": ["big5hkscs", "big5"],
    "E0_NIV": ["utf-8", "latin-1"],
    "E1_KJV": ["utf-8"],
    "E2_NASB": ["utf-8"],
    "E2_NASB_OLD": ["utf-8"],
    "H0_RHV": ["cp949"],
    "H1_GAE": ["cp949"],
    "H2_SAE": ["cp949"],
    "H2_SAENEW": ["cp949"],
    "H3_COGNEW": ["cp949"],
    "H4_FOOTNOTE": ["cp949"],
    "H6_HKJV": ["cp949"],
    "H7_HDB": ["cp949"],
    "H7_HDB_OLD": ["cp949"],
    "J0_KSNKI": ["cp949"],
    "J1_KKUG": ["cp949"],
    "J2_KSNKD": ["cp949"],
    "R0_RUSSIA": ["cp1251"],
}


@dataclass
class BlankVerse:
    translation: str
    book_index: int
    chapter: int
    verse: int
    source_file: str

    def ref(self) -> str:
        return f"{self.book_index:02d}:{self.chapter}:{self.verse}"


BOOK_NAMES = {
    1: "Genesis",
    2: "Exodus",
    3: "Leviticus",
    4: "Numbers",
    5: "Deuteronomy",
    40: "Matthew",
    41: "Mark",
    42: "Luke",
    43: "John",
    66: "Revelation",
}


def main() -> None:
    root = Path(__file__).resolve().parents[2] / "bibldoc"
    blanks: Dict[str, List[BlankVerse]] = defaultdict(list)

    for directory in sorted(root.iterdir()):
        if not directory.is_dir():
            continue
        if not any(directory.glob("OLD*.TXT")) and not any(directory.glob("NEW*.TXT")):
            continue
        encodings = ENCODING_HINTS.get(directory.name)
        for file_path in sorted(directory.glob("*.TXT")):
            if not file_path.name.upper().startswith(("OLD", "NEW")):
                continue
            for row in iter_verse_rows(file_path, directory.name, "unknown", encodings=encodings):
                if not row.content.strip():
                    blanks[directory.name].append(
                        BlankVerse(
                            translation=directory.name,
                            book_index=row.book_index,
                            chapter=row.chapter,
                            verse=row.verse,
                            source_file=file_path.name,
                        )
                    )

    report_path = Path(__file__).resolve().parents[2] / "docs" / "blank-verses.md"
    with report_path.open("w", encoding="utf-8") as md:
        md.write("# 빈 절/내용 누락 리포트\n\n")
        for translation, verses in sorted(blanks.items()):
            md.write(f"## {translation} ({len(verses)}개)\n\n")
            for verse in verses[:20]:  # 처음 20개만 상세 표기
                book_name = BOOK_NAMES.get(verse.book_index, str(verse.book_index))
                md.write(
                    f"- {book_name} {verse.chapter}:{verse.verse} (파일: {verse.source_file})\n"
                )
            if len(verses) > 20:
                md.write(f"- ... 등 {len(verses)}개 포함\n")
            md.write("\n")
        md.write("```json\n")
        summary = {
            t: [v.ref() for v in verses] for t, verses in sorted(blanks.items(), key=lambda x: x[0])
        }
        json.dump(summary, md, ensure_ascii=False, indent=2)
        md.write("\n````\n")

    print(f"리포트 저장: {report_path}")


if __name__ == "__main__":
    main()
