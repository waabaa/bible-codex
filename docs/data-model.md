# 데이터 모델 초안

## 핵심 테이블

### translations
- `id` (uuid, pk)
- `code` (text, unique)
- `language` (text)
- `title` (text)
- `description` (text)
- `copyright_notice` (text)
- 타임스탬프 (created_at, updated_at)

### scriptures
- `id` (bigserial, pk)
- `translation_id` (uuid, fk -> translations.id)
- `book` (text)
- `chapter` (int)
- `verse` (int)
- `content` (text)
- `content_normalized` (tsvector)
- `content_embedding` (vector)
- 인덱스: `(translation_id, book, chapter, verse)` unique

### commentaries
- `id` (bigserial, pk)
- `title` (text)
- `content` (text)
- `metadata` (jsonb)
- `content_embedding` (vector)
- `source` (text)

### hymns
- `id` (bigserial, pk)
- `number` (int)
- `title` (text)
- `lyrics` (text)
- `lyrics_normalized` (tsvector)
- `music_sheet_path` (text)
- `audio_path` (text)

### glossary_entries
- `id` (uuid, pk)
- `term` (text)
- `definition` (text)
- `aliases` (text[])
- `category` (text)

### user_profiles
- `id` (uuid, pk, equals auth.users.id)
- `display_name` (text)
- `role` (text)
- `church` (text)
- `settings` (jsonb)

### notes
- `id` (bigserial, pk)
- `user_id` (uuid)
- `entry_type` (enum: scripture, commentary, hymn)
- `entry_id` (bigint)
- `content` (text)
- `is_private` (boolean)

### transcription_sessions
- `id` (bigserial, pk)
- `user_id` (uuid)
- `translation_id` (uuid)
- `book` (text)
- `chapter` (int)
- `progress` (jsonb)
- `started_at` (timestamptz)
- `completed_at` (timestamptz)

### audit_logs
- `id` (bigserial, pk)
- `user_id` (uuid)
- `action` (text)
- `target` (jsonb)
- `ip_address` (inet)
- `metadata` (jsonb)
- `created_at` (timestamptz default now())

## 보조 테이블
- `security.roles`
- `security.permissions`
- `security.role_permissions`
- `security.user_roles`

## 인덱스/성능
- `gin` 인덱스: `scriptures.content_normalized`, `commentaries.content_embedding` (vector cosine)
- 파티셔닝: 대용량 번역본을 책/장 단위로 파티션 고려
- 캐시 테이블: 인기 구절, 추천 리스트 등 materialized view 활용

## RLS 정책 예시
- `translations`: 역할별 허용 번역본 리스트를 `security.role_permissions`에서 조회
- `scriptures`: 번역본 접근 권한이 있는 경우에만 SELECT 허용
- `notes`: 본인(`user_id = auth.uid()`) + 공유 대상(`shared_with` 컬럼 확장 시)

## 마이그레이션 전략
1. 기존 DB에서 CSV/JSON 추출
2. 임시 스테이징 테이블 생성 후 정규화 스크립트 실행
3. 데이터 검증(레코드 수, null 체크, 샘플 비교)
4. 대상 테이블에 upsert, 중복 처리
5. pgvector/tsvector 컬럼 업데이트
6. 최종 인덱스/정책 적용
