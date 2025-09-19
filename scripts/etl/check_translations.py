#!/usr/bin/env python3
"""bibldoc 번역본의 커버리지와 데이터 품질을 점검."""

from __future__ import annotations

import json
import sys
from collections import Counter, defaultdict
from dataclasses import asdict, dataclass
from pathlib import Path
from typing import Dict, Iterable, List, Optional, Set

if __package__ is None or __package__ == "":  # pragma: no cover - CLI 실행 편의
    sys.path.append(str(Path(__file__).resolve().parents[2]))
    from scripts.etl.scripture_parser import iter_verse_rows
else:  # pragma: no cover
    from .scripture_parser import iter_verse_rows

EXPECTED_BOOKS: Set[int] = set(range(1, 67))

ENCODING_HINTS: Dict[str, List[str]] = {
    "A0_AZER": ["latin-1"],
    "A0_AZER_back": ["latin-1"],
    "C0_GB": ["gb18030", "gb2312"],
    "C1_B5": ["big5hkscs", "big5", "cp950"],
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
class TranslationStats:
    translation: str
    total_verses: int
    book_count: int
    missing_books: List[int]
    blank_verses: int
    unknown_abbrs: List[str]
    sample_abbrs: List[str]

    def to_dict(self) -> Dict[str, object]:
        data = asdict(self)
        data["missing_books"] = self.missing_books
        data["unknown_abbrs"] = self.unknown_abbrs
        return data


def analyze_translation(directory: Path, translation: str) -> TranslationStats:
    encodings = ENCODING_HINTS.get(translation)
    books: Set[int] = set()
    total_verses = 0
    blank_verses = 0
    abbr_counter: Counter[str] = Counter()
    unknown_abbrs: Set[str] = set()

    for file_path in sorted(directory.glob("*.TXT")):
        if not file_path.name.upper().startswith(("OLD", "NEW")):
            continue
        for row in iter_verse_rows(file_path, translation, "unknown", encodings=encodings):
            total_verses += 1
            books.add(row.book_index)
            abbr_counter[row.book_abbr] += 1
            if not row.content:
                blank_verses += 1
            if row.book_abbr.startswith("??"):
                unknown_abbrs.add(row.book_abbr)

    missing = sorted(EXPECTED_BOOKS - books)
    sample_abbrs = [abbr for abbr, _ in abbr_counter.most_common(5)]
    return TranslationStats(
        translation=translation,
        total_verses=total_verses,
        book_count=len(books),
        missing_books=missing,
        blank_verses=blank_verses,
        unknown_abbrs=sorted(unknown_abbrs),
        sample_abbrs=sample_abbrs,
    )


def main() -> None:
    root = Path(__file__).resolve().parents[2] / "bibldoc"
    if not root.exists():
        raise SystemExit(f"bibldoc 디렉터리를 찾을 수 없습니다: {root}")

    stats: List[TranslationStats] = []
    for item in sorted(root.iterdir()):
        if not item.is_dir():
            continue
        if any(item.glob("OLD*.TXT")) or any(item.glob("NEW*.TXT")):
            stats.append(analyze_translation(item, item.name))

    doc_path = Path(__file__).resolve().parents[2] / "docs" / "translation-inventory.md"
    with doc_path.open("w", encoding="utf-8") as md:
        md.write("# 번역본 커버리지 점검\n\n")
        md.write("| 코드 | 총 절 수 | 포함 책 수 | 누락 책 인덱스 | 빈 절 수 | 의심 약어 | 대표 약어 |\n")
        md.write("|------|---------:|-----------:|----------------|---------:|-------------|-------------|\n")
        for stat in stats:
            md.write(
                f"| {stat.translation} | {stat.total_verses} | {stat.book_count} | "
                f"{'/'.join(map(str, stat.missing_books)) if stat.missing_books else '-'} | "
                f"{stat.blank_verses} | "
                f"{','.join(stat.unknown_abbrs) if stat.unknown_abbrs else '-'} | "
                f"{', '.join(stat.sample_abbrs)} |\n"
            )
        md.write("\n")
        md.write("````json\n")
        json.dump([stat.to_dict() for stat in stats], md, ensure_ascii=False, indent=2)
        md.write("\n````\n")

    print(f"검사 완료: {len(stats)}개 번역 결과를 {doc_path}에 저장했습니다.")


if __name__ == "__main__":
    main()
