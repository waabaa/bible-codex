# Supabase 배포 및 고속 검색 계획

## 1. 핵심 목표
- **전용 접근 제어**: Supabase Auth + RLS 정책으로 승인 사용자만 콘텐츠 열람.
- **고성능 검색**: 전문 검색/벡터 검색을 결합하여 평균 응답 100ms 미만을 목표.
- **AI 기반 자연어 질의**: pgvector 임베딩 + LLM 리랭킹.
- **데이터 무결성**: 블랭크 절/사본 차이를 `is_blank` 및 `scripture_variants`로 관리.

## 2. 데이터 파이프라인
1. `scripts/etl/export_scripture.py`로 번역별 CSV 생성 (UTF-8, 헤더 포함).
2. 빈 절은 `docs/blank-verses.md` 참고하여 `is_blank` 플래그 true.
3. TR 계열 본문은 `public.scripture_variants`에 저장.
4. `supabase/seeds/translations.json` → `scripts/etl/seed_translations.py` 실행 → SQL seed 생성.
5. Supabase CLI (`supabase db reset && supabase db push`)로 마이그레이션 적용.

## 3. 검색 설계
### 3.1 전문(full-text) 검색
- `content_normalized` (tsvector) 컬럼 유지 (한국어는 `pg_catalog.simple` + 형태소 사전 추가 검토).
- GIN 인덱스(`idx_scriptures_tsv`) 사용.
- Edge Function: `/functions/search/fulltext` → `select verse, ts_rank_cd(...) order by rank desc limit 50`.

### 3.2 의미(semantic) 검색
- `content_embedding`에 OpenAI `text-embedding-3-large` 또는 로컬 임베딩.
- HNSW 인덱스 (`vector_cosine_ops`) 이미 구성.
- API 흐름: 사용자 질의 → Edge Function에서 임베딩 → pgvector `order by content_embedding <#> :query` → 상위 N개 → 필요 시 LLM 리랭킹.

### 3.3 캐싱/성능 개선
- Supabase cache (pgbouncer) + Redis Edge Cache (Cloudflare Workers KV) 구성.
- 반복 질의 캐싱: `{translation}/{book}/{chapter}` 키.
- HTTP/2 + gzip, static CDN (Supabase Storage) 사용.
- 목표: Edge Function <30ms, DB 질의 <50ms, 네트워크 10~20ms → 총 <100ms.

## 4. 접근 제어
- `security.roles` / `security.permissions` / `security.user_roles` : 이미 기본 구조 존재.
- 신규 RLS: `scripture_variants`에 `import_content`, `view_restricted_content` 활용 (20250917_add_variants_rls.sql).
- Signed URL (Supabase Storage)로 찬송가 음원/이미지 제한.

## 5. 운영
- **모니터링**: Supabase Logflare + Grafana (쿼리 시간 추적) / Vercel Observability.
- **백업**: Supabase PITR + 주간 `pg_dump` (버전 관리 용 S3 암호화).
- **배포 파이프라인**: GitHub Actions → `supabase db push` + Next.js 빌드.
- **비상 계획**: DB 장애 시 읽기 전용 모드, CDN 캐시 fallback.

## 6. 향후 TODO
1. `docs/blank-verses.md` 기반으로 `scripts/etl`에 `mark_blank_verses.py` 추가하여 CSV 생성 시 자동 플래그.
2. 새한글성경 수집 → `translations`에 `KR_SAEHN` 등으로 추가.
3. Edge Function에 Zero-Downtime 배포 (트래픽 분리).
4. 자연어 Q&A 로그를 암호화 저장, 감사 로그(`audit_logs`) 연동.

## 7. 구현된 Edge Functions / Scripts
- `supabase/functions/search-fulltext` → `POST` `{ query, translationCode?, limit?, logResponse? }`
- `supabase/functions/search-semantic` → 자연어 질의 + OpenAI 임베딩 활용
  - 배포: `supabase functions deploy search-fulltext --project-ref ...`
  - 환경변수:
    - `SUPABASE_URL`, `SUPABASE_SERVICE_ROLE_KEY`
    - `OPENAI_API_KEY` (semantic 전용)
- `scripts/etl/embed_scriptures.py` → 미생성 임베딩을 batch로 채움
  - `EMBED_BATCH_SIZE`, `EMBED_SLEEP` 환경변수로 조정 가능
