"""찬송가 데이터 파싱 유틸."""

from __future__ import annotations

import html
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, Iterable, Iterator, List, Optional

from .encoding import decode_bytes

INDEX_PATTERN = re.compile(r"^(?P<number>\d{3})\s*-\s*(?P<title>[^-]+?)(?:\s*-\s*(?P<reference>[^-]*?))?(?:\s*-\s*(?P<category>.+))?$")
LYRIC_PATTERN = re.compile(
    r"^[^0-9]*(?P<number>\d{3})[:：](?P<section>\d{1,2})\s*(?P<text>.*)$"
)
LEADING_SECTION_PATTERN = re.compile(r"^(?P<section>\d{1,2})[\s.]+")


@dataclass(slots=True)
class HymnMeta:
    number: int
    title: str
    reference: Optional[str]
    category: Optional[str]


@dataclass(slots=True)
class HymnLyric:
    number: int
    section: int
    text: str
    source_file: str


def normalize(text: str) -> str:
    text = html.unescape(text)
    text = text.replace("\ufeff", "").strip()
    return re.sub(r"\s+", " ", text)


def parse_index_file(path: Path, encodings: Optional[Iterable[str]] = None) -> Dict[int, HymnMeta]:
    raw = decode_bytes(path.read_bytes(), encodings=encodings)
    result: Dict[int, HymnMeta] = {}
    for line_no, line in enumerate(raw.splitlines(), start=1):
        stripped = line.strip()
        if not stripped:
            continue
        match = INDEX_PATTERN.match(stripped)
        if not match:
            print(f"[WARN] 찬송가 색인 파싱 실패: {path} (line {line_no}): {stripped}")
            continue
        number = int(match.group("number"))
        title = normalize(match.group("title"))
        reference = normalize(match.group("reference")) if match.group("reference") else None
        category = normalize(match.group("category")) if match.group("category") else None
        result[number] = HymnMeta(number=number, title=title, reference=reference, category=category)
    return result


def iter_hymn_lyrics(
    data_directory: Path,
    encodings: Optional[Iterable[str]] = None,
) -> Iterator[HymnLyric]:
    for text_path in sorted(data_directory.glob("HYMNDATA*.TXT")):
        raw = decode_bytes(text_path.read_bytes(), encodings=encodings)
        for line_no, line in enumerate(raw.splitlines(), start=1):
            stripped = line.strip()
            if not stripped:
                continue
            match = LYRIC_PATTERN.match(stripped)
            if not match:
                print(f"[WARN] 찬송가 가사 파싱 실패: {text_path} (line {line_no}): {stripped}")
                continue
            number = int(match.group("number"))
            section = int(match.group("section"))
            text = normalize(match.group("text"))
            # 후렴 파트는 텍스트 선두에 다시 "9" 등 절 번호가 반복되기도 함 → 제거
            leading = LEADING_SECTION_PATTERN.match(text)
            if leading and int(leading.group("section")) == section:
                text = text[leading.end() :].strip()
            yield HymnLyric(number=number, section=section, text=text, source_file=text_path.name)


__all__ = ["HymnMeta", "HymnLyric", "parse_index_file", "iter_hymn_lyrics"]
