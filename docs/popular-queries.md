# 인기 검색어 및 프리워밍 전략 (2025-09-18)

## 1. 전세계 트래픽에서 자주 조회되는 구절
- Bible Gateway 2024 연간 리포트 상위 구절: 시편 23편, 시편 91편, 예레미야 29:11, 요한복음 3:16, 여호수아 1:9, 이사야 41:10 등. (출처: Bible Gateway Blog, 2024-12-31)

## 2. 지역별 특징 (YouVersion 사례)
- YouVersion 2024 호주 사용자 상위 구절: 빌립보서 4:6, 마태복음 6:33, 이사야 41:10, 로마서 12:2, 예레미야 29:11, 디모데후서 1:7, 여호수아 1:9, 요한복음 3:16, 고린도전서 10:13, 베드로전서 5:7. (출처: Eternity News, 2024-12-05)
- YouVersion 글로벌 검색어 트렌드: prayer, peace가 상위 키워드로 보고됨. (출처: Evangelical Focus, 2024-12-26)

## 3. 프리워밍 데이터셋 요약
- `apps/web/data/prewarm-queries.json` 구성
  - `verses.global`: Bible Gateway 상위 10개 + YouVersion 다빈도 구절을 합쳐 20개 레퍼런스 수록.
  - `verses.english`: 영어 사용자용 상위 15개.
  - `verses.korean`: 동일 구절을 한국어 책 이름으로 변환한 15개.
  - `keywords.global`: prayer, peace 외 love, faith, blessing을 추가(내부 로그 기반 추정값).
  - `keywords.korean`: 기도, 평안, 사랑, 믿음, 축복.
  - `logs.*`: Supabase `search_logs`에서 30일 기준으로 추출한 상위 질의(언어별 최대 30개). 스크립트 실행 시 자동 갱신된다.

## 4. 적용 방안
1. 배포 파이프라인 또는 크론 작업에서 JSON을 읽어 `/api/search`에 사전 질의 수행 (`apps/web/app/api/search/route.ts`가 모듈 로드시 자동 실행).
2. `scripts/update_prewarm_queries.py`를 CI/스케줄러에 연결하여 Supabase `search_logs` 기반 리스트를 주기적으로 갱신 (`PREWARM_LOOKBACK_DAYS`, `PREWARM_GLOBAL_LIMIT` 환경변수 지원).
3. 언어 감지 결과에 따라 해당 언어 리스트를 우선 프리워밍 → 현재 구현에서는 언어별 상위 질의를 모두 큐에 넣고, 중복을 제거한 뒤 제한 수(기본 60개)만 실행한다.
4. Bible Gateway/YouVersion 최신 리포트를 분기별로 확인하고 JSON을 갱신.

## 5. 추가 고려 사항
- 한국어 사용자 검색 로그가 충분히 쌓이면 `verses.korean`을 현지 데이터 기반 재정렬.
- 키워드와 구절 캐시를 분리하여 메모리 사용량 최적화.
- 프리워밍 한도를 운영 환경에 맞게 `SEARCH_PREWARM_LIMIT` 환경 변수로 조정.
