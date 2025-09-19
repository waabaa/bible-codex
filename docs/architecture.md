# 아키텍처 개요

## 시스템 구성
- **클라이언트**: Next.js + TypeScript 기반 웹 애플리케이션
- **인증/인가**: Supabase Auth (이메일/OTP) + 역할 기반 권한 체계
- **API & 서버 로직**: Supabase Edge Functions (Deno) 또는 Next.js Route Handlers
- **데이터베이스**: Supabase Postgres (pgvector, RLS, 파티셔닝)
- **스토리지**: Supabase Storage (찬송가 악보, 음원, 이미지)
- **검색/AI**: pgvector 기반 임베딩 검색 + LLM 연동(OpenAI API 또는 내부 LLM 게이트웨이)
- **모니터링**: Supabase Dashboard, Logflare/Datadog, Better Uptime 등 외부 서비스 연동

## 데이터 흐름
1. 사용자는 웹 앱에서 인증을 수행한다.
2. 클라이언트는 Supabase JS SDK를 통해 Postgres/Storage에 접근하며, 모든 요청은 RLS 정책을 통과해야 한다.
3. 자연어 검색 요청은 Edge Function에서 처리하고, 필요한 경우 LLM API를 호출한다.
4. 필사 진행 상황, 노트, 감사 로그 등은 Postgres에 저장된다.
5. 관리자 작업(데이터 업로드, 권한 변경 등)은 Edge Function을 통해 수행되어 감사 로그에 기록된다.

## 권한 모델
- **admin**: 시스템 설정, 데이터 업로드, 사용자/권한 관리
- **editor**: 데이터 등록/수정, 승인 요청 처리
- **member**: 전체 본문/콘텐츠 열람, 필사/노트 기능 사용
- **guest**: 일부 공개 콘텐츠 열람, 승급 요청 가능

각 역할은 `public.users`, `auth.users`, `security.roles`, `security.role_permissions` 테이블을 통해 관리되며, RLS 정책은 사용자 역할을 기반으로 한다.

## 에지 함수 예시
- `search/fulltext`: 본문/사전/찬송가 통합 검색
- `search/semantic`: 텍스트 임베딩 및 LLM 후처리
- `admin/import`: CSV/JSON 데이터 업로드 및 정규화
- `activity/log`: 감사 로그 수집

## 향후 고려 사항
- 멀티테넌시(교회/기관별 독립 워크스페이스)
- 모바일 앱(React Native/Expo)
- 오프라인 캐싱(PWA)
- 추가 LLM 모델 선택(비용/정책 준수 검토)
