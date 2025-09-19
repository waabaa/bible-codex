"""성경 사전 데이터 파싱."""

from __future__ import annotations

import html
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, List, Optional

from .encoding import decode_bytes

ENTRY_SPLIT_PATTERN = re.compile(r"\n\s*\$\$\s*\n", re.MULTILINE)
TAG_PATTERN = re.compile(r"<[^>]+>")


@dataclass(slots=True)
class DictionaryEntry:
    term: str
    content: str
    source_file: str


def _normalize(text: str) -> str:
    text = html.unescape(text)
    text = TAG_PATTERN.sub("", text)
    text = text.replace("\r", "")
    text = text.replace("\u3000", " ")
    text = text.replace("\ufeff", "")
    lines = [line.strip() for line in text.split("\n")]
    filtered = [line for line in lines if line]
    return "\n".join(filtered)


def parse_dictionary(
    path: Path,
    encodings: Optional[Iterable[str]] = None,
) -> List[DictionaryEntry]:
    raw = decode_bytes(path.read_bytes(), encodings=encodings)
    chunks = ENTRY_SPLIT_PATTERN.split(raw)
    entries: List[DictionaryEntry] = []
    skipped = 0
    for chunk in chunks:
        stripped = chunk.strip()
        if not stripped:
            continue
        if "\t" not in stripped:
            skipped += 1
            continue
        term, body = stripped.split("\t", 1)
        entries.append(
            DictionaryEntry(
                term=_normalize(term),
                content=_normalize(body),
                source_file=path.name,
            )
        )
    if skipped:
        print(f"[WARN] {path.name}: 탭 구분자가 없는 항목 {skipped}개를 건너뜀")
    return entries


__all__ = ["DictionaryEntry", "parse_dictionary"]
