# FaithHub (Working Title)

Supabase 기반의 성경 통합 데이터 허브 프로젝트입니다. 다국어 성경 번역본, 성경사전, 찬송가 등 자료를 안전하게 관리하고 자연어 검색과 필사 기능을 제공하는 것을 목표로 합니다.

## 주요 목표
- Supabase Postgres 및 Storage에 기존 데이터셋 이관
- 허가된 사용자만 접근 가능한 인증·인가 체계 구축
- 자연어 검색, 성경 필사, 참고자료 열람 등 영성 훈련 도구 제공

## 현재 상태
- Supabase + 로컬 SQLite 동시 지원 검색 API 구축
- Vitest 기반 로컬/통합 테스트 작성 (`npm run test`)
- 운영 자동화 스크립트/문서(`docs/`) 정리 완료

## 향후 일정 (요약)
1. 데이터 구조 및 권한 정책 확정 (분석/설계)
2. ETL 파이프라인으로 초기 데이터 이관
3. MVP 기능 개발 (검색, 필사, 관리자 도구)
4. AI 기반 고급 검색/추천 기능 추가
5. 보안·통합 테스트 및 베타 오픈

자세한 로드맵과 설계 문서는 `docs/` 디렉터리를 참고하세요.

## 빠른 시작 (오프라인 모드)
1. 루트에서 `npm install`
2. `apps/web/.env.local`에 아래 항목을 설정 (필요 시 `.env.example` 참고)
   ```
   NEXT_PUBLIC_SUPABASE_URL=https://qablqnletqerbeplogze.supabase.co
   NEXT_PUBLIC_SUPABASE_ANON_KEY=...
   SUPABASE_SERVICE_ROLE_KEY=...
   SEARCH_USE_SQLITE=1
   LOCAL_SQLITE_PATH=../../local_bible.db
   ```
3. 개발 서버 실행: `npm run dev:sqlite --workspace apps/web`
4. 브라우저에서 `http://localhost:3000/search` (포트 충돌 시 Next.js가 자동 조정)

## 테스트
- `npm run lint --workspace apps/web`
- `npm run test --workspace apps/web`
