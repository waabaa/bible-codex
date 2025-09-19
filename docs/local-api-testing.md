# 로컬 API 테스트 가이드

## 1. 환경 변수 준비
`apps/web/.env.local` 파일에 아래 값을 채웁니다.

```
NEXT_PUBLIC_SUPABASE_URL="https://qablqnletqerbeplogze.supabase.co"
NEXT_PUBLIC_SUPABASE_ANON_KEY="<anon-key>"
SUPABASE_SERVICE_ROLE_KEY="<service-role-key>"   # 서버 전용, 외부 노출 금지
OPENAI_API_KEY="<optional: semantic 검색용>"
# 로컬 SQLite 검색을 사용하려면 아래 두 줄을 추가
SEARCH_USE_SQLITE=1
LOCAL_SQLITE_PATH="../../local_bible.db"  # 기본값은 프로젝트 루트의 local_bible.db
```

> `SUPABASE_SERVICE_ROLE_KEY` 는 서버 전용입니다. 로컬 테스트가 끝나면 Supabase 대시보드에서 재발급하세요.

> `SEARCH_USE_SQLITE=1`로 설정하면 `/api/search`가 Supabase RPC 대신 로컬 SQLite(`local_bible.db`)를 참조합니다. 의미 검색(semantic mode)은 비활성화되며, full-text 전용으로 동작합니다.

## 2. Edge Function 배포
의미 검색을 사용하려면 두 함수를 배포하세요.

```bash
supabase functions deploy search-fulltext --project-ref qablqnletqerbeplogze
supabase functions deploy search-semantic --project-ref qablqnletqerbeplogze
```

### 로컬에서 Edge Function 테스트 (선택)
```bash
supabase functions serve search-fulltext --project-ref qablqnletqerbeplogze
supabase functions serve search-semantic --env-file .env.local
```
이후 `functions/v1` 주소를 `localhost`로 변경하여 호출할 수 있습니다.

## 3. Next.js 개발 서버 실행
```
cd apps/web
npm install
npm run dev
```

브라우저에서 `http://localhost:3000/search` 에 접속하면 성경 검색 테스트 UI가 표시됩니다.
- **전문 검색**: RPC `search_scriptures`를 호출해 빠르게 결과를 반환합니다.
- **의미 검색**: Edge Function `search-semantic`을 호출해 임베딩 기반 유사 구절을 반환합니다 (OpenAI API 필요).
- **번역본 자동 필터**: “전체” 모드에서 검색어의 문자 스크립트를 분석하여 해당 언어 번역본만 조회합니다. 예) 한글 → 한국어, 영문 → 영어·아제르바이잔어, 한자 → 중국/일본어 등.

## 4. 직접 API 호출 예시
```bash
curl http://localhost:3000/api/search \
  -H 'Content-Type: application/json' \
  -d '{"query":"태초", "translationCode":"H1_GAE", "mode":"fulltext"}'
```

## 5. 문제 해결
- 401 오류: `SUPABASE_SERVICE_ROLE_KEY` 또는 `NEXT_PUBLIC_SUPABASE_ANON_KEY` 확인
- 의미 검색 실패: Edge Function 미배포 or `OPENAI_API_KEY` 누락
- 임베딩 미생성 절이 많다면 `scripts/etl/embed_scriptures.py`를 실행해 `content_embedding`을 채우세요.

이 절차로 로컬 환경에서 Supabase와 연동된 성경 검색 API를 테스트할 수 있습니다.
- “전체” 검색 결과에는 찬송가(공통 558곡) 섹션도 함께 표시되며, 더보기 버튼으로 10곡씩 추가 조회할 수 있습니다.
