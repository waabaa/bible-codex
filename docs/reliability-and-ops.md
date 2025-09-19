# 연결 안정성과 운영 전략

## 1. 데이터베이스 연결
- **Connection Pooler (IPv4)**: `postgresql://postgres.<project-ref>@aws-1-ap-northeast-2.pooler.supabase.com:6543/postgres`
  - Session 모드: 장기 트랜잭션(ETL)용
  - Transaction 모드: 서버리스/Edge용 (준비 중인 기능에 맞추어 URL 변경)
- **자동 재시도**: 드라이버(psycpog/pg)에서 exponential backoff (예: 100ms, 200ms, 500ms) 적용.
- **하트비트**: Edge Function에서 5분마다 `select 1` 수행해 커넥션 상태 점검.

## 2. 백업 및 복구
- Supabase PITR (Point-in-Time Recovery) 기본 활성화.
- 주간 `pg_dump`를 GitHub Actions로 S3에 저장:
  ```yaml
  - name: Nightly backup
    run: |
      pg_dump "$SUPABASE_CONN" > backup_$(date +%F).sql
      aws s3 cp backup_$(date +%F).sql s3://faithhub-backup/
  ```
- 대규모 장애 시 읽기 전용 모드: CDN 캐시 + 스냅샷 데이터로 뷰어 fallback.

## 3. 모니터링
- Supabase Observability(쿼리 시간, 에러) → Slack webhook 알림
- Vercel/Next.js에 APM(OpenTelemetry) 활성화
- Edge Function 로그: Logflare + BigQuery (장기 보관)
- **로컬/프리프로덕션 캐시 지표**: `GET /api/metrics/search` 호출 시 아래 통계 제공
  ```json
  {
    "generatedAt": "2025-09-18T02:40:00Z",
    "metrics": {
      "counters": {
        "cacheHit": 128,
        "cacheMiss": 42,
        "prewarmScheduled": 60,
        "prewarmCompleted": 59,
        "prewarmFailed": 1,
        "rpcCall": 180,
        "rpcError": 2
      },
      "rpcLatency": { "count": 180, "p50": 72.4, "p90": 108.2, "p99": 145.8, "max": 149.1 }
    }
  }
  ```
- `POST /api/metrics/search` + body `{"action":"reset","secret":"<opt>"}`로 카운터 재설정 (`SEARCH_METRIC_RESET_SECRET` 환경변수 지원)
- 프리워밍 파이프라인: `scripts/update_prewarm_queries.py`를 크론(예: 하루 1회)에 등록해 `apps/web/data/prewarm-queries.json`을 갱신.
- CLI 모니터링: `./scripts/collect_metrics.mjs --reset` (옵션) 실행으로 로컬/운영 메트릭을 즉시 확인하거나 초기화할 수 있음. `METRICS_ENDPOINT` 환경 변수로 대상 URL을 지정한다.
- Prometheus 통합: `/api/metrics/search/prometheus` 엔드포인트를 스크레이프 대상으로 등록하고, `faithhub_search_rpc_latency` summary의 p90을 120 ms 임계값으로 경보 설정.
- 파일 로그: `SEARCH_LOG_DIR=/var/log/faithhub/search` 환경 변수를 설정하면 일별 JSON Lines 로그가 생성된다. (자세한 내용은 `docs/logging-guide.md` 참고)

## 4. 성능 알림 임계값
- 쿼리 시간이 200ms 초과하는 경우 alert
- LLM 호출 실패율 > 5% → 회로 차단(Circuit breaker) 후 full-text fallback

## 5. 번역본별 뷰어 아키텍처
- Next.js 라우팅: `/bible/[translation]/[book]/[chapter]`
- getServerSideProps에서 Supabase RPC 호출 → 66권 공통 스키마(`book`,`chapter`,`verse`)
- Footnote/variants 탭 제공: `scripture_variants` 조회 + TR/TEXTUS 레이블
- 프리페치: 챕터 전후를 동시에 로드해 페이지 이동시 지연 제거

## 6. 자동화 파이프라인
- GitHub Actions `deploy.yml`
  1. `npm ci` + `npm run lint` + `npm run build`
  2. `supabase db push` (pooler 사용)
  3. Edge Function deploy (`supabase functions deploy`)
- Supabase Access Token은 GitHub Secrets에 저장, 워크플로 종료 후 rotate

## 7. 보안
- `service_role` 키는 서버 전용, 사용 후 즉시 재발급
- REST API 호출은 `anon` 키만 사용 + RLS로 번역본별 접근 권한 분리
- 감사 로그(`public.audit_logs`)에 주요 액션 기록, 6개월 보관 후 Glacier

이 문서를 기준으로 운영 표준을 수립하고, 장애 대응·배포 파이프라인을 정비할 수 있습니다.
