#!/usr/bin/env python3
"""Supabase REST API를 이용해 데이터를 업로드합니다.

사전 작업: Supabase SQL Editor에서 `supabase/migrations/*.sql` 내용을 순서대로 실행하여
스키마와 RLS를 먼저 세팅하세요. 그 다음 아래 환경 변수를 지정하고 실행합니다.

  export SUPABASE_PROJECT_REF="qablqnletqerbeplogze"
  export SUPABASE_SERVICE_ROLE_KEY="<service_role>"

(서비스 키는 반드시 안전하게 보관하고, 작업 후 재발급하세요.)
"""

from __future__ import annotations

import json
import os
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Dict, Iterable, List

# 프로젝트 정보와 REST endpoint
PROJECT_REF = os.environ.get("SUPABASE_PROJECT_REF")
SERVICE_ROLE_KEY = os.environ.get("SUPABASE_SERVICE_ROLE_KEY")

if not PROJECT_REF or not SERVICE_ROLE_KEY:
    sys.exit("환경 변수 SUPABASE_PROJECT_REF, SUPABASE_SERVICE_ROLE_KEY를 설정하세요.")

REST_URL = f"https://{PROJECT_REF}.supabase.co/rest/v1"

HEADERS = {
    "apikey": SERVICE_ROLE_KEY,
    "Authorization": f"Bearer {SERVICE_ROLE_KEY}",
    "Content-Type": "application/json",
    "Prefer": "return=minimal"
}

ROOT = Path(__file__).resolve().parents[1]
TRANSLATIONS_JSON = ROOT / "supabase" / "seeds" / "translations.json"
BLANK_VERSE_MD = ROOT / "docs" / "blank-verses.md"

sys.path.insert(0, str(ROOT))
from scripts.etl.scripture_parser import load_translation_directory, VerseRow  # type: ignore


LANG_MAP = {
    "A0_AZER": "az-Latn",
    "A0_AZER_back": "az-Latn",
    "C0_GB": "zh-CN",
    "C1_B5": "zh-TW",
    "E0_NIV": "en-US",
    "E1_KJV": "en-US",
    "E2_NASB": "en-US",
    "E2_NASB_OLD": "en-US",
    "H0_RHV": "ko-KR",
    "H1_GAE": "ko-KR",
    "H2_SAE": "ko-KR",
    "H2_SAENEW": "ko-KR",
    "H3_COGNEW": "ko-KR",
    "H4_FOOTNOTE": "ko-KR",
    "H6_HKJV": "ko-KR",
    "H7_HDB": "ko-KR",
    "H7_HDB_OLD": "ko-KR",
    "J0_KSNKI": "ja-JP",
    "J1_KKUG": "ja-JP",
    "J2_KSNKD": "ja-JP",
    "R0_RUSSIA": "ru-RU",
}

BIBLDOC = ROOT / "bibldoc"


def rest_request(method: str, path: str, data: bytes | None = None, headers: Dict[str, str] | None = None) -> bytes:
    req_headers = HEADERS.copy()
    if headers:
        req_headers.update(headers)
    req = urllib.request.Request(
        url=f"{REST_URL}/{path}",
        data=data,
        headers=req_headers,
        method=method,
    )
    try:
        with urllib.request.urlopen(req) as resp:
            return resp.read()
    except urllib.error.HTTPError as exc:  # pragma: no cover
        body = exc.read().decode()
        raise RuntimeError(f"HTTP {exc.code} {exc.reason}: {body}") from exc


def upload_translations() -> None:
    rows = json.loads(TRANSLATIONS_JSON.read_text(encoding="utf-8"))
    payload = json.dumps(rows).encode()
    rest_request(
        "POST",
        "translations",
        data=payload,
        headers={
            "Prefer": "resolution=merge-duplicates",  # upsert
        },
    )


def batch(iterable: Iterable[VerseRow], size: int) -> Iterable[List[VerseRow]]:
    buf: List[VerseRow] = []
    for item in iterable:
        buf.append(item)
        if len(buf) >= size:
            yield buf
            buf = []
    if buf:
        yield buf


def upload_scriptures() -> None:
    for directory in sorted(BIBLDOC.iterdir()):
        if not directory.is_dir():
            continue
        if not any(directory.glob("OLD*.TXT")):
            continue
        code = directory.name
        language = LANG_MAP.get(code, "unknown")
        print(f"[UPLOAD] {code} ({language})")
        rows = load_translation_directory(directory, code, language)
        for chunk in batch(rows, 500):
            payload = [
                {
                    "translation_code": r.translation_code,
                    "language": r.language,
                    "book_index": r.book_index,
                    "book_name": r.book_name,
                    "book_abbr": r.book_abbr,
                    "chapter": r.chapter,
                    "verse": r.verse,
                    "content": r.content,
                    "source_file": r.source_file,
                }
                for r in chunk
            ]
            data = json.dumps(payload).encode()
            rest_request(
                "POST",
                "scriptures",
                data=data,
                headers={
                    "Prefer": "resolution=ignore-duplicates,return=minimal"
                },
            )
            time.sleep(0.2)  # rate limiting


def mark_blank_verses() -> None:
    text = BLANK_VERSE_MD.read_text(encoding="utf-8")
    start = text.find("```json")
    end = text.rfind("```")
    if start == -1 or end == -1:
        print("[WARN] blank verse JSON을 찾을 수 없어 건너뜁니다.")
        return
    payload = json.loads(text[start + 7:end].strip())
    for translation, refs in payload.items():
        for ref in refs:
            book_index, chapter, verse = map(int, ref.split(":"))
            body = json.dumps({
                "is_blank": True,
                "notes": "Blank verse (critical apparatus)",
            }).encode()
            query = (
                f"scriptures?translation_code=eq.{translation}"
                f"&book_index=eq.{book_index}"
                f"&chapter=eq.{chapter}"
                f"&verse=eq.{verse}"
            )
            rest_request("PATCH", query, data=body)
            time.sleep(0.05)


def main() -> None:
    upload_translations()
    upload_scriptures()
    mark_blank_verses()
    print("완료")


if __name__ == "__main__":
    main()
