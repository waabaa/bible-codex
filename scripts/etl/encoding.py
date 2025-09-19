"""인코딩 관련 헬퍼."""

from __future__ import annotations

from functools import lru_cache
from pathlib import Path
from typing import Iterable, Optional

DEFAULT_ENCODINGS: tuple[str, ...] = (
    "utf-8",
    "cp949",
    "euc-kr",
    "big5",
    "gb2312",
    "iso-8859-1",
    "cp1251",
    "johab",
)


def decode_bytes(data: bytes, encodings: Optional[Iterable[str]] = None) -> str:
    """가능한 인코딩 목록을 순회하며 디코딩."""

    candidates = list(encodings or DEFAULT_ENCODINGS)
    errors: list[str] = []
    for enc in candidates:
        try:
            return data.decode(enc)
        except UnicodeDecodeError as exc:  # pragma: no cover - fallback 로직
            errors.append(f"{enc}: {exc.reason}")
            continue

    for enc in candidates:
        try:
            return data.decode(enc, errors="ignore")
        except UnicodeDecodeError:
            continue
    raise UnicodeDecodeError(
        "unknown",
        data,
        0,
        len(data),
        "인코딩 식별 실패: " + ", ".join(errors),
    )


@lru_cache(maxsize=1024)
def read_text(path: Path, encodings: Optional[Iterable[str]] = None) -> str:
    """파일을 읽어 문자열로 반환."""

    return decode_bytes(path.read_bytes(), encodings=encodings)


__all__ = ["decode_bytes", "read_text", "DEFAULT_ENCODINGS"]
