# ETL 스크립트 사용 가이드

`bibldoc/` 자료를 Supabase에 적재하기 위한 Python 기반 ETL 도구 모음입니다. 모든 스크립트는 `scripts/etl/` 디렉터리에 위치하며, Python 3.10 이상 환경을 가정합니다.

## 1. 준비
- 가상환경 생성 후 `requirements.txt` 설치 (현재 필수 패키지는 없음).
- 실행 예시
  ```bash
  cd /home/waabaa/projects/3
  python3 scripts/etl/export_scripture.py E1_KJV KJV en-US --encodings cp949 utf-8 --output ./temp/kjv.csv
  ```

## 2. 주요 모듈
- `scripture_parser.py`
  - `iter_verse_rows(path, translation_code, language)`: 단일 성경 파일을 절 단위로 스트리밍.
  - `load_translation_directory(dir, ...)`: 번역본 전체(OLD/NEW 체계) 로드.
  - `export_to_csv(rows, output_path)`: CSV 저장.
- `hymn_parser.py`
  - `parse_index_file(path)`: `HYMNIDX.TXT`에서 곡명·주제 메타데이터 추출.
  - `iter_hymn_lyrics(data_dir)`: `HYMNDATA*.TXT`를 절 단위로 파싱.
- `dictionary_parser.py`
  - `parse_dictionary(path)`: `dictionary.txt`를 항목별(`term`, `content`) 리스트로 반환.
- `book_order.py`
  - `from_file_index("OLD01.TXT")` 등으로 책 메타데이터 조회.
- `encoding.py`
  - `decode_bytes`에서 다중 인코딩 후보를 시험.

## 3. 샘플 워크플로우
1. **성경 번역본 CSV 추출**
   ```bash
   python3 scripts/etl/export_scripture.py H2_SAE KOR_SAE ko-KR --encodings cp949 --output ./temp/sae.csv
   ```
2. **찬송가 메타/가사 병합**
   ```python
   from pathlib import Path
   from scripts.etl.hymn_parser import parse_index_file, iter_hymn_lyrics

   index = parse_index_file(Path('bibldoc/H0_HYMN/DATA/HYMNIDX.TXT'), encodings=['cp949'])
   lyrics = list(iter_hymn_lyrics(Path('bibldoc/H0_HYMN/DATA'), encodings=['cp949']))
   ```
   이후 Pandas 혹은 CSV writer로 `hymns`, `hymn_verses` 테이블 스테이징 파일 생성.
3. **사전 데이터 추출**
   ```python
   from pathlib import Path
   from scripts.etl.dictionary_parser import parse_dictionary

   entries = parse_dictionary(Path('bibldoc/DICT_KCM/dictionary.txt'), encodings=['cp949'])
   ```

## 4. 향후 확장 포인트
- Johab(옛한글) 인코딩 전용 변환 유틸 추가 (`J*` 디렉터리용).
- Supabase `COPY` 명령에 맞춘 CSV 헤더/열 순서 지정.
- ETL 파이프라인을 CLI(예: `typer`) 기반으로 통합하고, 번역본/사전/찬송가 일괄 변환 명령 추가.
- S3 업로드/백업 자동화 스크립트.

## 5. 디렉터리 구조
```
scripts/etl/
 ├── __init__.py
 ├── book_order.py
 ├── dictionary_parser.py
 ├── encoding.py
 ├── export_scripture.py
 ├── hymn_parser.py
 └── scripture_parser.py
```

필요 시 이 가이드를 갱신하여 신규 파서 모듈과 실행 예시를 추가하세요.
