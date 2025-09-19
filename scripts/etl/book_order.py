"""책 순서 및 메타데이터.

`docs/book-order.md`를 코드에서 재사용하기 위해 동일 정보를 상수로 정의합니다.
"""

from __future__ import annotations

from dataclasses import dataclass
from typing import Dict, List, Tuple


@dataclass(frozen=True)
class BookMeta:
    index: int
    testament: str
    name: str
    abbr: str


BOOKS: Tuple[BookMeta, ...] = (
    BookMeta(1, "OT", "Genesis", "Gen"),
    BookMeta(2, "OT", "Exodus", "Exod"),
    BookMeta(3, "OT", "Leviticus", "Lev"),
    BookMeta(4, "OT", "Numbers", "Num"),
    BookMeta(5, "OT", "Deuteronomy", "Deut"),
    BookMeta(6, "OT", "Joshua", "Josh"),
    BookMeta(7, "OT", "Judges", "Judg"),
    BookMeta(8, "OT", "Ruth", "Ruth"),
    BookMeta(9, "OT", "1 Samuel", "1Sam"),
    BookMeta(10, "OT", "2 Samuel", "2Sam"),
    BookMeta(11, "OT", "1 Kings", "1Kgs"),
    BookMeta(12, "OT", "2 Kings", "2Kgs"),
    BookMeta(13, "OT", "1 Chronicles", "1Chr"),
    BookMeta(14, "OT", "2 Chronicles", "2Chr"),
    BookMeta(15, "OT", "Ezra", "Ezra"),
    BookMeta(16, "OT", "Nehemiah", "Neh"),
    BookMeta(17, "OT", "Esther", "Esth"),
    BookMeta(18, "OT", "Job", "Job"),
    BookMeta(19, "OT", "Psalms", "Ps"),
    BookMeta(20, "OT", "Proverbs", "Prov"),
    BookMeta(21, "OT", "Ecclesiastes", "Eccl"),
    BookMeta(22, "OT", "Song of Songs", "Song"),
    BookMeta(23, "OT", "Isaiah", "Isa"),
    BookMeta(24, "OT", "Jeremiah", "Jer"),
    BookMeta(25, "OT", "Lamentations", "Lam"),
    BookMeta(26, "OT", "Ezekiel", "Ezek"),
    BookMeta(27, "OT", "Daniel", "Dan"),
    BookMeta(28, "OT", "Hosea", "Hos"),
    BookMeta(29, "OT", "Joel", "Joel"),
    BookMeta(30, "OT", "Amos", "Amos"),
    BookMeta(31, "OT", "Obadiah", "Obad"),
    BookMeta(32, "OT", "Jonah", "Jonah"),
    BookMeta(33, "OT", "Micah", "Mic"),
    BookMeta(34, "OT", "Nahum", "Nah"),
    BookMeta(35, "OT", "Habakkuk", "Hab"),
    BookMeta(36, "OT", "Zephaniah", "Zeph"),
    BookMeta(37, "OT", "Haggai", "Hag"),
    BookMeta(38, "OT", "Zechariah", "Zech"),
    BookMeta(39, "OT", "Malachi", "Mal"),
    BookMeta(40, "NT", "Matthew", "Matt"),
    BookMeta(41, "NT", "Mark", "Mark"),
    BookMeta(42, "NT", "Luke", "Luke"),
    BookMeta(43, "NT", "John", "John"),
    BookMeta(44, "NT", "Acts", "Acts"),
    BookMeta(45, "NT", "Romans", "Rom"),
    BookMeta(46, "NT", "1 Corinthians", "1Cor"),
    BookMeta(47, "NT", "2 Corinthians", "2Cor"),
    BookMeta(48, "NT", "Galatians", "Gal"),
    BookMeta(49, "NT", "Ephesians", "Eph"),
    BookMeta(50, "NT", "Philippians", "Phil"),
    BookMeta(51, "NT", "Colossians", "Col"),
    BookMeta(52, "NT", "1 Thessalonians", "1Thess"),
    BookMeta(53, "NT", "2 Thessalonians", "2Thess"),
    BookMeta(54, "NT", "1 Timothy", "1Tim"),
    BookMeta(55, "NT", "2 Timothy", "2Tim"),
    BookMeta(56, "NT", "Titus", "Titus"),
    BookMeta(57, "NT", "Philemon", "Phlm"),
    BookMeta(58, "NT", "Hebrews", "Heb"),
    BookMeta(59, "NT", "James", "Jas"),
    BookMeta(60, "NT", "1 Peter", "1Pet"),
    BookMeta(61, "NT", "2 Peter", "2Pet"),
    BookMeta(62, "NT", "1 John", "1John"),
    BookMeta(63, "NT", "2 John", "2John"),
    BookMeta(64, "NT", "3 John", "3John"),
    BookMeta(65, "NT", "Jude", "Jude"),
    BookMeta(66, "NT", "Revelation", "Rev"),
)


def by_index() -> Dict[int, BookMeta]:
    """Index(1~66) → BookMeta 매핑."""

    return {book.index: book for book in BOOKS}


def by_abbr() -> Dict[str, BookMeta]:
    """약어 → BookMeta 매핑 (대소문자 무시)."""

    return {book.abbr.lower(): book for book in BOOKS}


def from_file_index(filename: str) -> BookMeta:
    """OLDxx / NEWxx 파일명을 받아 BookMeta를 반환."""

    stem = filename.upper().replace(".TXT", "")
    if stem.startswith("OLD"):
        offset = int(stem[3:])
        index = offset
    elif stem.startswith("NEW"):
        offset = int(stem[3:])
        index = 39 + offset
    else:
        raise ValueError(f"지원하지 않는 파일명 형식: {filename}")

    mapping = by_index()
    try:
        return mapping[index]
    except KeyError as exc:
        raise ValueError(f"Book index {index} 매핑 실패") from exc


__all__: List[str] = ["BookMeta", "BOOKS", "by_index", "by_abbr", "from_file_index"]
