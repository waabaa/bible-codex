"""성경 번역본 파싱 유틸."""

from __future__ import annotations

import csv
import html
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Iterator, List, Optional

from . import book_order
from .encoding import decode_bytes

VERSE_PATTERN = re.compile(
    r"^(?P<abbr>\S+)\s+(?P<chapter>\d{1,3})[:：](?P<verse>\d{1,3})\s*(?P<text>.*)$"
)
ALT_VERSE_PATTERN = re.compile(
    r"^(?P<chapter>\d{1,3})[:：](?P<verse>\d{1,3})\s*(?P<text>.*)$"
)
TAG_PATTERN = re.compile(r"<[^>]+>")
WHITESPACE_PATTERN = re.compile(r"\s+")


@dataclass(slots=True)
class VerseRow:
    translation_code: str
    language: str
    book_index: int
    book_name: str
    book_abbr: str
    chapter: int
    verse: int
    content: str
    source_file: str

    def as_dict(self) -> dict[str, str | int]:
        return {
            "translation_code": self.translation_code,
            "language": self.language,
            "book_index": self.book_index,
            "book_name": self.book_name,
            "book_abbr": self.book_abbr,
            "chapter": self.chapter,
            "verse": self.verse,
            "content": self.content,
            "source_file": self.source_file,
        }


def normalize_text(text: str) -> str:
    """HTML 엔티티/태그 제거 및 공백 정리."""

    text = html.unescape(text)
    text = TAG_PATTERN.sub("", text)
    text = text.replace("\u3000", " ")
    text = text.replace("\ufeff", "")
    text = text.strip()
    text = WHITESPACE_PATTERN.sub(" ", text)
    return text


def iter_verse_rows(
    file_path: Path,
    translation_code: str,
    language: str,
    encodings: Optional[Iterable[str]] = None,
) -> Iterator[VerseRow]:
    """한 권의 텍스트 파일을 순회하며 절 단위 데이터 생성."""

    raw = decode_bytes(file_path.read_bytes(), encodings=encodings)
    book_meta = book_order.from_file_index(file_path.name)

    for line_no, line in enumerate(raw.splitlines(), start=1):
        stripped = line.strip()
        if not stripped or stripped.startswith(";"):
            continue
        match = VERSE_PATTERN.match(stripped)
        if not match:
            alt_match = ALT_VERSE_PATTERN.match(stripped)
            if alt_match:
                abbr = book_meta.abbr
                chapter = int(alt_match.group("chapter"))
                verse = int(alt_match.group("verse"))
                text = alt_match.group("text")
            else:
                print(f"[WARN] 구문 분석 실패: {file_path} (line {line_no}): {stripped[:80]}")
                continue
        else:
            abbr = match.group("abbr")
            chapter = int(match.group("chapter"))
            verse = int(match.group("verse"))
            text = match.group("text")
            if abbr in {"??", "??"}:
                abbr = book_meta.abbr

        yield VerseRow(
            translation_code=translation_code,
            language=language,
            book_index=book_meta.index,
            book_name=book_meta.name,
            book_abbr=abbr,
            chapter=chapter,
            verse=verse,
            content=normalize_text(text),
            source_file=file_path.name,
        )


def export_to_csv(
    verse_rows: Iterable[VerseRow],
    output_path: Path,
    include_header: bool = True,
) -> None:
    """절 데이터를 CSV로 저장."""

    fieldnames = [
        "translation_code",
        "language",
        "book_index",
        "book_name",
        "book_abbr",
        "chapter",
        "verse",
        "content",
        "source_file",
    ]
    output_path.parent.mkdir(parents=True, exist_ok=True)
    with output_path.open("w", newline="", encoding="utf-8") as csvfile:
        writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
        if include_header:
            writer.writeheader()
        for row in verse_rows:
            writer.writerow(row.as_dict())


def load_translation_directory(
    directory: Path,
    translation_code: str,
    language: str,
    encodings: Optional[Iterable[str]] = None,
) -> List[VerseRow]:
    """OLD/NEW 파일 전체를 읽어 리스트 반환."""

    rows: List[VerseRow] = []
    for path in sorted(directory.glob("*.TXT")):
        if not path.name.upper().startswith(("OLD", "NEW")):
            continue
        rows.extend(iter_verse_rows(path, translation_code, language, encodings=encodings))
    return rows


__all__ = [
    "VerseRow",
    "iter_verse_rows",
    "export_to_csv",
    "load_translation_directory",
]
