# 검색 리포트 자동화 (2025-09-19)

## 1. 개요
- 로그 → 요약 → 메트릭 → 리포트 → Supabase 적재까지 한 번에 실행할 수 있는 스크립트 세트를 제공합니다.
- 구성 요소
  1. `scripts/summarize_search_logs.py` – JSON Lines 로그를 일별 통계로 요약
  2. `scripts/generate_search_report.py` – 요약/메트릭을 Markdown 리포트로 변환
  3. `scripts/build_search_report.sh` – 위 두 스크립트 + 메트릭 수집을 자동 실행
  4. `scripts/publish_search_report.py` – 리포트 요약을 Supabase 테이블에 업로드 (dry-run 지원)

## 2. Supabase 테이블 준비
```sql
create table if not exists public.search_reports (
  report_date date primary key,
  generated_at timestamptz not null,
  total_requests integer not null,
  cache_hit_rate numeric(6,4) not null,
  avg_duration_ms numeric not null,
  p95_duration_ms numeric not null,
  supabase_rpc_p90_ms numeric,
  cache_hits integer,
  cache_misses integer,
  summary_json jsonb not null,
  metrics_json jsonb
);

alter table public.search_reports enable row level security;

create policy "search_reports_admin"
  on public.search_reports for all
  using (auth.role() = 'service_role')
  with check (auth.role() = 'service_role');
```
> 필요 시 관리자 전용 RLS 정책을 세분화하세요.

## 3. 자동 리포트 생성 예시 (cron)
```bash
#!/bin/bash
set -euo pipefail

LOG_DIR="/var/log/faithhub/search"
METRICS_ENDPOINT="https://service.example/api/metrics/search"
REPORT_MD="/tmp/search_report.md"
REPORT_TITLE="FaithHub 일일 검색 리포트"

./scripts/build_search_report.sh "$LOG_DIR" "$METRICS_ENDPOINT" "$REPORT_MD" "$REPORT_TITLE"
# 예: 리포트를 Slack/Email/Git에 업로드
aws s3 cp "$REPORT_MD" s3://faithhub-reports/$(date +%F).md
```

## 4. Supabase 업로드 예시
```bash
SUMMARY_JSON=$(mktemp)
METRICS_JSON=$(mktemp)

python3 scripts/summarize_search_logs.py /var/log/faithhub/search > "$SUMMARY_JSON"
curl -sf "https://service.example/api/metrics/search" > "$METRICS_JSON"

SUPABASE_URL=https://qablqnletqerbeplogze.supabase.co \
SUPABASE_SERVICE_ROLE_KEY=... \
python3 scripts/publish_search_report.py "$SUMMARY_JSON" --metrics "$METRICS_JSON"
```

### Dry-run (payload 확인)
```bash
python3 scripts/publish_search_report.py summary.json --metrics metrics.json --dry-run
```

## 5. 권장 운영 플로우
1. cron/CI에서 `build_search_report.sh` 실행 → Markdown 리포트 생성.
2. 같은 워크플로에서 `publish_search_report.py`로 Supabase에 요약 적재.
3. 리포트를 Notion/Git 저장소/Slack 등에 게시하고, Supabase 테이블을 Grafana Data Source 등으로 연결해 주간 대시보드를 구성.
4. `search_reports` 테이블을 기반으로 인기 쿼리, 캐시 히트율, RPC 지연 추세를 시각화해 SLA 관리.

## 6. 향후 확장 아이디어
- Supabase Edge Function으로 리포트 업로드를 대체(서버리스 환경), Slack Webhook 자동 발송.
- `publish_search_report.py`에 `--attachments` 옵션을 추가해 Markdown 리포트를 Storage에 업로드.
- `search_reports`와 `search_logs`를 조인해 번역본별 캐시 히트율을 Materialized View로 제공.
