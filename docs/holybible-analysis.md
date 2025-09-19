# HolyBible.or.kr 구조 및 기능 메모 (2025-09-18)

## 주요 메뉴/링크 (홈페이지 HTML 파싱 기반)
- 번역본 바로가기: 개역개정(`/B_GAE/`), 개역한글(`/B_RHV/`), 공동번역 개정(`/B_COGNEW/`), 새번역(`/B_SAENEW/`), NIV(`/B_NIV/`), KJV(`/B_KJV/`), NASB(`/B_NASB/`), 중국어(간체 `/BIBLE_cgb/`, 번체 `/BIBLE_cb5/`), 아제르바이잔(`/BIBLE_azer/`) 등.
- 찬송가: 새찬송가(`/NHYMN/`), 통일찬송가(`/HYMN/`).
- 사전 검색: `/fsearch.php`, `/B_dict_new/cgi/bdictftxt.php`.
- 365일 성경읽기: `/365bible.php` 및 일자별 본문(`B_GAE/cgi/365bibleftxt.php?FN=...`).
- 인기 구절: `/B_GAE/cgi/ft_v_top50.php` (Top 50).
- 외부 링크: 대한성서공회, KCM, 교회 관련 사이트 등.

## 페이지 특징
- 메인 페이지는 EUC-KR 인코딩, 프레임 없이 정적 HTML + CGI 링크 조합.
- 검색은 CGI 스크립트(`/BIBLE/` 이하 `bibleftxt.php`)로 동작하며, 질의 파라미터 `VR`, `VL`(book), `CN`(chapter), `PN`(verse) 등을 전달.
- 번역본 비교는 URL 패턴 `/BIBLE/BIB_PARA/` 형태(HTML 검사 필요)로 프레임 분할 방식을 사용.
- 365 성경 읽기 자료는 번역본별로 파일(`FN`)을 매핑해 제공.
- 검색 창은 상단 고정 메뉴(`BIB_FRIEND/`, `BDISP/` 등)를 통해 다양한 도구 (표준어 검색, 영문 목차 등)를 선택하도록 구성.

## 경험적 속도 추정
- 단순 HTTP 요청 시 HTML 응답 속도는 수백 밀리초대(국내 호스팅, 정적 페이지 기반).
- 검색 결과 페이지가 미리 생성된 정적/캐시 파일을 읽어오는 방식이므로 Supabase RPC 호출 대비 체감 속도가 빠름.
- API 호출 없이 링크 이동만으로 결과 페이지 (예: `/B_GAE/cgi/bibleftxt.php?VR=9&VL=4&CN=6&PN=24`) 로딩.

## Supabase 기반으로 재현할 기능 목록
1. **다국어 번역본 뷰어**: `/bible/[translation]/[book]/[chapter]` 라우트.
2. **번역본 비교**: 두 개 이상의 번역본을 좌우 분할하여 동일 본문 표시.
3. **검색**: 현재 구현한 `/api/search`를 캐시/동의어 fallback 구조로 최적화.
4. **찬송가 서비스**: 새찬송가/통일찬송가 가사/코드 전부 제공.
5. **365일 성경읽기**: 날짜별 본문·묵상 자료를 정적 페이지로 빌드.
6. **인기 구절/검색어**: `search_logs` 기반 Materialized View + UI 위젯.
7. **사전 조회**: `glossary_entries` + 추후 공동번역 각주(필요 시) 제공.

## 참고 URL 샘플
- 홈: http://www.holybible.or.kr/
- 개역개정 본문 샘플: http://www.holybible.or.kr/B_GAE/cgi/bibleftxt.php?VR=9&VL=1&CN=1&PN=1
- 365일 본문 샘플: http://www.holybible.or.kr/B_GAE/cgi/365bibleftxt.php?FN=091900&VR=GAE
- 인기 구절: http://www.holybible.or.kr/B_GAE/cgi/ft_v_top50.php
