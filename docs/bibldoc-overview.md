# `bibldoc/` 데이터셋 분석

Supabase 업로드를 위해 `/bibldoc` 디렉터리의 자료를 유형별로 분류하고, 인코딩/구조/정제 전략을 정리했습니다. 각 데이터 묶음은 고유한 전처리 파이프라인을 요구하므로 아래 표와 노트를 참고하여 ETL 스크립트를 설계하세요.

## 1. 디렉터리별 요약

| 폴더 | 분류 | 언어/버전 추정 | 주요 파일 패턴 | 인코딩(추정) | 특이사항 |
|------|------|----------------|-----------------|--------------|-----------|
| `365BIBLE/` | 묵상 자료 | 한국어 | `0101`~`1231` (하루 1파일) | CP949/EUC-KR | 줄 시작 `;` 로 소제목, 본문은 다중 단락. 날짜별 본문/찬송/묵상 요약 포함. |
| `A0_AZER/`, `A0_AZER_back/` | 성경 번역 | 아제르바이잔어 | `OLD01.TXT`~`OLD39.TXT`, `NEW01.TXT`~`NEW27.TXT` | UTF-8(HTML 엔티티) | `_back` 디렉터리는 책 약어(`MAT`) 보존, 본문 내 `&#287;` 등 HTML 엔티티 존재. 최신본(`A0_AZER`) 선두 토큰이 `??`로 손실된 듯. |
| `C0_GB/` | 성경 번역 | 중국어 간체 (GB) | 동일 패턴 | GB2312 | 행당 책 약어(`Mat`) 존재, 본문은 간체. |
| `C1_B5/` | 성경 번역 | 중국어 번체 (Big5) | 동일 패턴 | Big5-HKSCS | `xx2` 파일에 `CHNNEWxx` 목록. 일부 보조 C 프로그램 흔적(a.out 등) 무시. |
| `DICT_KCM/` | 성경 사전 | 한국어 | `dictionary.txt` | CP949 | 항목 구분 `	` 와 `$$`, HTML `<IMG>` 태그 포함. `_old` 백업 파일 존재. |
| `DICT_MLB/` | 성경 사전 | 한국어 | `dictionary.txt`, `Dic.txt` | CP949 | 구조 동일, `meta2sem_rule` 등 전처리 스크립트 잔재 포함. |
| `E0_NIV/` | 성경 번역 | 영어(NIV) | `OLD/NEW` 66파일 | ASCII | 파일 첫 토큰이 `??`, 책명 누락 → 파일명 기반 매핑 필요. |
| `E1_KJV/` | 성경 번역 | 영어(KJV) | 동일 | ASCII | 책 약어 유지(`MAT`). |
| `E2_NASB/`, `E2_NASB_OLD/` | 성경 번역 | 영어(NASB, 최신/구판) | 동일 | ASCII | 두 버전 모두 책 약어가 `??`, 텍스트 차이 존재. |
| `H0_HYMN/`, `H1_NHYMN/` | 찬송가 | 한국어 | `001.txt`~`?`. `DATA/HYMNDATA*.TXT`, `HYMNIDX.TXT` | CP949 | 단일 행(숫자+본문). `DATA/`는 절 단위(`�� 001:1`) 상세, 요절·분류 포함. `H1_NHYMN`은 확장판(724곡, `vname.txt`에 제목). |
| `H0_RHV/` | 성경 번역 | 한국어(개역한글 추정) | `OLD/NEW` | CP949 | 책 토큰 `??` → 파일명 매핑 필요. 부가 C 소스 존재. |
| `H1_GAE/` | 성경 번역 | 한국어(개역개정 추정) | 동일 | CP949 | 책 약어 `gen`, `mat` 등 소문자. |
| `H2_SAE/`, `H2_SAENEW/` | 성경 번역 | 한국어(새번역/개정) | 동일 | CP949 | 구판/신판 비교 가능. |
| `H3_COGNEW/` | 성경 번역 | 한국어(공동번역 개정판) | 동일 | CP949 | 현대어 스타일. |
| `H4_FOOTNOTE/` | 주석/대조 | 한국어 | 동일 | CP949 | 본문이 성경 구절 참조(`?? 04:4 �� 8:3...`). 각 절마다 상호참조 footnote. |
| `H6_HKJV/` | 성경 번역 | 한국어(KJV 직역, HTML 태그 포함) | 동일 | CP949 + HTML 태그 | `<font class=...>` 등 마크업 제거 필요. |
| `H7_HDB/`, `H7_HDB_OLD/` | 성경 번역 | 한국어(현대인의 성경 추정) | 동일 | CP949 | `gen` 소문자 서두, 구판/신판. |
| `J0_KSNKI/`, `J1_KKUG/`, `J2_KSNKD/` | 성경 번역 | 한국어 옛한글/혼용 | 동일 | Johab/CP949 혼재 | 가독성 낮으며 책 토큰 `??`. 특수 한글 조합 → 유니코드 조합형 변환 필요. |
| `R0_RUSSIA/` | 성경 번역 | 러시아어 | 동일 | UTF-8(HTML 엔티티) | `&#1056;` 등 HTML 엔티티. `vlist.txt`에 책명(키릴 문자) HTML 엔티티로 표기. |
| `README` | 문서 | - | - | EUC-KR | 인코딩 깨짐 상태. 원본 정보 제한. |
| `c_ch_cnt`, `c_ch_cnt.c` 등 | 유틸 | C 코드/바이너리 | - | - | 과거 글자수 체크 도구. 사용 불필요. |

## 2. 공통 파일 구조

- 모든 번역본은 **66권 파일 분할** 구조를 공유합니다.
  - 구약: `OLD01.TXT`~`OLD39.TXT` → `docs/book-order.md` 참조.
  - 신약: `NEW01.TXT`~`NEW27.TXT`.
- 한 행은 기본적으로 `BOOK_ABBR␠CC:VV␠본문` 형태이나, 일부 번역(`??`)은 책 약어가 손실되어 있습니다. 이 경우 **파일명 + 행의 장·절 패턴**으로 식별합니다.
- UTF-8이 아닌 자료가 다수이므로, Supabase 적재 전 **UTF-8 변환과 화이트스페이스 정규화**가 필요합니다.

## 3. 전처리/ETL 권장 절차

1. **인코딩 탐지 및 일괄 변환**
   - CP949/EUC-KR → `iconv -f cp949 -t utf-8`.
   - GB2312 → UTF-8 (`iconv -f gb2312 -t utf-8`).
   - Big5 → UTF-8 (`iconv -f big5 -t utf-8`).
   - Johab(옛한글) 파일은 `iconv -f johab -t utf-8` 또는 `python`에서 `codecs.decode` 활용. 변환 후 조합형 한글 정규화(NFC) 필요.
   - HTML 엔티티 포함 파일은 UTF-8 변환 후 `html.unescape()`로 디코드.

2. **책/장/절 파싱**
   - 정규식 예시: `^(?P<abbr>\S+)\s+(?P<chapter>\d{2}|\d{1,3}):(?P<verse>\d{2}|\d{1,3})\s+(?P<text>.*)$`.
   - 책 약어가 `??`인 경우 `abbr` 무시, 대신 현재 파일 인덱스를 `docs/book-order.md`와 매핑하여 `book_code`/`book_name` 채움.
   - 장·절 좌측 0 패딩(`01`) 유지 또는 정수 변환 후 저장.

3. **메타데이터 구성**
   - `translations` 테이블에 디렉터리명, 언어, 버전, 출처 URL/저작권 정보를 기록.
   - `translation_files`(스테이징) → `translation_id`, `book_index`, `file_path` 저장 후 로드 작업 자동화.
   - `H0_HYMN/DATA/HYMNIDX.TXT` 등은 제목·성구·분류를 파싱하여 `hymns` + `hymn_meta` 테이블에 나눠 저장.

4. **Supabase 적재 흐름**
   - 임시 스테이징 테이블(`stg_scriptures`)에 CSV COPY.
   - 장/절 sort key(`book_order, chapter, verse`)로 정렬 후 `scriptures` 테이블에 UPSERT.
   - `content_normalized`는 `to_tsvector('simple', content)` 등으로 후처리, `content_embedding`은 별도 Embedding 파이프라인.
   - 찬송가·사전은 각각 전용 테이블(`hymns`, `glossary_entries`)에 INSERT.

5. **검증**
   - 장·절 카운트 검증: 각 책별 최대 절 수를 기존 표준과 비교.
   - 표본 구절 비교(예: 요3:16)로 번역 식별.
   - 인코딩 스트립 후 깨진 문자(`�`) 검사.

## 4. 데이터 유형별 세부 전략

### 성경 번역본
- **책 매핑**: `OLDxx/NEWxx` 번호 → `docs/book-order.md`. 장절 패턴을 통해 본문 유효성 검사.
- **다국어 처리**: 언어 코드 추정
  - 한국어 계열(`H*`, `J*`): `ko-KR` / `ko-KR-x-johab` 등 세분화.
  - 중국어: `zh-CN` (`C0_GB`), `zh-TW` (`C1_B5`).
  - 영어: `en-US`.
  - 러시아어: `ru-RU`.
  - 아제르바이잔어: `az-Latn`.
- **중복/버전 관리**: `_OLD`, `_back` 디렉터리는 별도 translation row로 등록하거나, 차이 비교 후 최신본 선택.
- **HTML/마크업 제거**: `H6_HKJV`, `A0_AZER_back`, `R0_RUSSIA` 등은 HTML 엔티티/태그 제거 후 trim.

### 찬송가 (`H0_HYMN`, `H1_NHYMN`)
- 본문 파일: `곡번호` + 가사 한 줄. 절 구분은 `DATA/HYMNDATA*.TXT` 참조.
- `HYMNIDX.TXT`: `번호 - 제목 - 성구 - 주제` 포맷 → `split(' - ')` → `hymn_id`, `title`, `reference`, `category` 저장.
- `HYMNDATA*.TXT`: `�� 001:1` → `verse` 번호, `:1` 절. 다중 파일이 누적 데이터를 구성 (파일 분할). 합쳐서 병합.
- `vname.txt`(`H1_NHYMN`): 확장판 제목 리스트. 기존 index와 join.

### 성경 사전 (`DICT_KCM`, `DICT_MLB`)
- 항목 구분자 `$$`. 각 항목은 `용어	본문`. 본문 내부 HTML 제거 필요.
- 이미지는 Supabase Storage에 저장하고, 항목에는 이미지 URL/alt 정보만 남길 수 있음.
- 필요 시 `meta2sem_rule` 등 규칙 파일을 참고하여 품사/범주 태깅.

### 365BIBLE
- 파일명 `MMDD` → 날짜 key. 파일 내부는 `;섹션명` 으로 구분 → `묵상`, `기도`, `본문` 등 구획 추출.
- Supabase에는 `reading_plans` 테이블을 만들어 `(plan_id, date, section, content)` 구조로 적재.

### Footnote (`H4_FOOTNOTE`)
- 각 행 `?? CC:VV ...` → 책 약어 `??` (손실). 파일명으로 책 결정.
- `본문`은 참조 구절: `'�� 5:2'` 등. 콤마/대시로 복수 구절 → JSON 배열로 파싱.
- Supabase `scripture_references` 테이블: `(translation_id, book, chapter, verse, references[])` 추천.

### Johab 계열 (`J0`, `J1`, `J2`)
- 텍스트가 조합형 한글이 아닌 옛한글 코드로 저장되어 있어, 파이썬 `codecs.decode(data, 'johab')` 후 Unicode NFC로 변환해야 정상 표시.
- 변환 후에도 확장 한글자 사용 가능성 → 폰트 이슈 고려.

## 5. 폴더 정리/무시 대상

- `a.out`, `test.c`, `xx`, `xx.sort` 등은 과거 유틸/임시 파일로 Supabase 업로드에 불필요. 버전 관리 제외 가능.
- `c_ch_cnt`, `c_ch_cnt.c` 등은 예전 글자수 검사 도구. 필요 시 별도 보관하되 ETL에서는 사용하지 않음.

## 6. 다음 단계 제안

1. `scripts/etl/` 디렉터리에 **언어별 변환 파이프라인** (Python) 초안 작성.
   - 공통 베이스: `parse_book_file(path, translation_code)`.
   - 인코딩/엔티티 처리 유틸: `ensure_utf8()`, `decode_html_entities()`.
2. Supabase에 `translations`/`hymns` 등 메타데이터 시드 스크립트 작성.
3. 소량 샘플(예: `E1_KJV/OLD01.TXT`, `H0_HYMN/001.txt`)로 PoC 업로드 후 API 테스트.
4. 긴급 저작권/라이선스 확인: 각 번역본 사용 범위 명시 필요.

---
본 문서는 향후 ETL 스크립트와 마이그레이션 작성 시 기준 문서로 활용하세요. 추가 세부 분석이 필요하면 개별 디렉터리별 샘플을 확장해 정규 표현식 및 변환 규칙을 확정하면 됩니다.
