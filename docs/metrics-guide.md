# 검색 메트릭 수집 가이드 (2025-09-18)

- `GET /api/metrics/search`
  - 반환: `generatedAt`, `counters`, `rpcLatency(p50/p90/p99/max/total)`
  - 운영 배포 시 인증 장치가 필요하면 WAF/IP 제한 또는 프록시 앞단에서 보호
- `GET /api/metrics/search/prometheus`
  - Prometheus 텍스트 포맷(`text/plain; version=0.0.4`)으로 동일 메트릭을 노출
  - 주요 지표: `faithhub_search_cache_hits`, `faithhub_search_rpc_latency`(summary), `faithhub_search_rpc_latency_max`
- `POST /api/metrics/search`
  - 본문: `{"action":"reset", "secret":"<선택>"}`
  - 환경변수 `SEARCH_METRIC_RESET_SECRET`를 설정하면 일치하는 경우에만 초기화

## 2. CLI 스크립트
```
./scripts/collect_metrics.mjs
```
- 기본 대상: `http://localhost:3000/api/metrics/search`
- 환경변수 `METRICS_ENDPOINT=https://my-app.example/api/metrics/search` 지정 시 운영 환경 조회 가능
- 카운터 초기화 예시
  ```bash
  METRICS_ENDPOINT=https://my-app/api/metrics/search \
    SEARCH_METRIC_RESET_SECRET=prod-secret \
    ./scripts/collect_metrics.mjs --reset prod-secret
  ```

## 3. 스케줄링 예시
### 3.1 GitHub Actions (매시 1회)
```yaml
- name: Collect search metrics
  run: |
    METRICS_ENDPOINT=${{ secrets.PROD_METRICS_ENDPOINT }} \
    ./scripts/collect_metrics.mjs > metrics_$(date +"%Y%m%d%H").log
  cron: '0 * * * *'
```

### 3.2 Linux cron (로컬 관제)
```
0 * * * * METRICS_ENDPOINT=https://staging/api/metrics/search \ 
  /home/service/projects/faithhub/scripts/collect_metrics.mjs >> /var/log/faithhub/metrics.log 2>&1
```

## 4. 대시보드 연동
- 수집된 로그를 Loki/Elasticsearch로 적재 후 Grafana에서 메트릭 그래프화
- `rpcLatency`의 p90이 120ms 이상이면 Slack 알림, `rpcError` 증가 시 이메일 발송 등 Rule 기반 경보 설정

## 5. 향후 확장 아이디어
- `/api/metrics/search`에서 JSON 이외 Prometheus 텍스트 포맷 노출 (선택)
- Edge Function과의 통합: 동일 메트릭 스키마를 Edge에도 적용해 전체 검색 파이프라인 가시성 확보
- 장기 추세 저장: Supabase `metrics_daily` 테이블에 cron으로 집계 결과 기록
