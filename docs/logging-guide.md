# 검색 로그 운영 가이드 (2025-09-18)

## 1. 기능 개요
- `SEARCH_LOG_DIR` 환경 변수를 설정하면 `/api/search`는 매 요청 결과를 JSON Lines 형식으로 기록합니다.
- 파일 경로: `<SEARCH_LOG_DIR>/search-YYYY-MM-DD.log`
- 각 레코드는 다음 필드를 포함합니다.
  ```json
  {
    "timestamp": "2025-09-18T04:05:00.123Z",
    "queryHash": "c2f5…",
    "queryLength": 3,
    "translationCode": "all",
    "mode": "fulltext",
    "resultCount": 12,
    "cacheStatus": "hit",
    "durationMs": 18.42,
    "languages": ["ko"]
  }
  ```
- 실제 질의 문자열은 SHA-256 해시(`queryHash`)로 대체되어 개인정보 노출을 피합니다.

## 2. 환경 변수
- `SEARCH_LOG_DIR`: 로그 파일을 저장할 디렉터리 (예: `/var/log/faithhub/search`).
  - 디렉터리가 없으면 자동 생성됩니다.
  - 설정하지 않으면 파일 로깅은 비활성화됩니다.

## 3. 파일 회전 및 보존
- 애플리케이션이 날짜가 바뀔 때마다 새 파일을 생성합니다.
- 시스템 수준 로그 회전 도구(logrotate 등)을 이용해 용량 관리 및 보존 정책(예: 30일) 적용을 권장합니다.

### logrotate 예시
```
/var/log/faithhub/search/search-*.log {
    daily
    rotate 30
    compress
    missingok
    notifempty
}
```

## 4. 보안 주의 사항
- 검색어는 해시만 남지만, `queryLength`와 언어 정보로 추론 가능성이 있으므로 로그 접근 권한을 최소화하세요.
- 민감 환경에서는 로그 암호화 또는 중앙화된 보안 로그 저장소(예: Cloud Logging, Elastic) 사용을 검토하세요.

## 5. 기타
- 앱 종료 시 로그 스트림을 닫기 위해 `closeSearchLogger()` 헬퍼를 제공하지만, 일반적인 서버 환경에서는 프로세스 종료 시 자동으로 처리됩니다.
- 향후 필요 시 queryHash 외에 추가 마스킹(예: HMAC)이나 사용자 ID 등 메타데이터를 확장할 수 있습니다.
- 로그 요약: `scripts/summarize_search_logs.py /var/log/faithhub/search --limit 14` 명령으로 최근 14일간 총 요청 수, 캐시 히트율, 평균/95퍼센타일 응답 시간을 JSON으로 출력할 수 있습니다.
- 리포트 출력: 요약 JSON을 기반으로 `scripts/generate_search_report.py summary.json --output report.md`를 실행하면 Markdown 리포트를 생성하여 위키/노션 등으로 바로 공유할 수 있습니다. `--metrics metrics.json` 옵션을 추가하면 `/api/metrics/search` 응답(JSON)을 함께 병합해 캐시/지연 지표까지 표시됩니다. 일괄 자동화를 위해 `scripts/build_search_report.sh /var/log/faithhub/search https://.../api/metrics/search report.md`를 크론에 등록해 매일 리포트를 생성할 수 있습니다.
