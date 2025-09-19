#!/usr/bin/env python3
"""단일 번역본을 CSV로 내보내는 CLI."""

from __future__ import annotations

import argparse
import sys
from pathlib import Path
from typing import List, Optional

if __package__ is None or __package__ == "":  # pragma: no cover - 스크립트 실행 지원
    sys.path.append(str(Path(__file__).resolve().parents[2]))
    from scripts.etl.scripture_parser import export_to_csv, load_translation_directory
else:  # pragma: no cover
    from .scripture_parser import export_to_csv, load_translation_directory


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="bibldoc 번역본 → CSV 변환")
    parser.add_argument("translation_dir", help="`bibldoc` 하위 번역본 디렉터리 이름")
    parser.add_argument("translation_code", help="저장 시 사용할 번역 코드 (예: KJV)")
    parser.add_argument("language", help="언어 코드 (예: en-US)")
    parser.add_argument(
        "--root",
        default=Path(__file__).resolve().parents[2] / "bibldoc",
        type=Path,
        help="데이터셋 루트 경로 (기본값: repo/bibldoc)",
    )
    parser.add_argument(
        "--output",
        default=Path.cwd() / "output.csv",
        type=Path,
        help="CSV 출력 경로 (기본값: ./output.csv)",
    )
    parser.add_argument(
        "--encodings",
        nargs="+",
        default=None,
        help="시도할 인코딩 목록 (예: cp949 utf-8)",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    translation_path = args.root / args.translation_dir
    if not translation_path.exists():
        raise SystemExit(f"디렉터리를 찾을 수 없습니다: {translation_path}")

    encodings: Optional[List[str]] = args.encodings if args.encodings else None
    rows = load_translation_directory(
        translation_path,
        translation_code=args.translation_code,
        language=args.language,
        encodings=encodings,
    )
    export_to_csv(rows, Path(args.output))
    print(f"완료: {len(rows)}개 절을 {args.output}에 저장했습니다.")


if __name__ == "__main__":
    main()
