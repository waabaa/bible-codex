# 자연어 검색 파이프라인 설계

## 1. 목표
- 질문형 입력(예: "예수의 기적" → 관련 구절) 대응
- 의미 기반 검색 + LLM 요약/답변
- 개인정보/저작권 보호: 질의·응답 로그 암호화 저장

## 2. 처리 흐름
1. **전처리 ETL** – `scripts/etl/embed_scriptures.py` (예시)로 pgvector 컬럼 갱신
2. **질의 처리** – Edge Function `search-semantic`
3. **후처리** – LLM으로 답변 생성, 필요 시 근거 구절 인용
4. **로그** – `public.search_logs`에 익명화된 질의/결과 저장

## 3. 임베딩 생성 스크립트 예시
```python
# scripts/etl/embed_scriptures.py
from __future__ import annotations
import os
from pathlib import Path
import psycopg
import openai

PROJECT_REF = os.environ['SUPABASE_PROJECT_REF']
DB_PASSWORD = os.environ['SUPABASE_DB_PASSWORD']
OPENAI_KEY = os.environ['OPENAI_API_KEY']
openai.api_key = OPENAI_KEY

conn = psycopg.connect(
    f"postgresql://postgres.qablqnletqerbeplogze:{DB_PASSWORD}"
    f"@aws-1-ap-northeast-2.pooler.supabase.com:6543/postgres?sslmode=require"
)
cur = conn.cursor()
cur.execute("select id, content from public.scriptures where content_embedding is null limit 1000")
rows = cur.fetchall()
for verse_id, content in rows:
    embedding = openai.Embedding.create(model='text-embedding-3-large', input=content)
    cur.execute("update public.scriptures set content_embedding = %s where id = %s", (embedding['data'][0]['embedding'], verse_id))
conn.commit()
```
> 실제 구현 시 배치 크기·에러 처리·비용 계산 추가 필요.

## 4. LLM 질의 후처리
- Edge Function에서 상위 N개의 구절을 반환 → Next.js API Route에서 OpenAI API 사용
- 템플릿 예시
```ts
const prompt = `질문: ${question}\n\n아래 구절을 참고하여 요약 답변과 근거 목록을 한국어로 작성하세요.\n\n${results.map((r, i) => `[${i+1}] ${r.book} ${r.chapter}:${r.verse} ${r.content}`).join('\n')}`
```
- 답변과 함께 근거 구절 index를 노출해 신뢰성 확보

## 5. 검색 로그 스키마
```sql
create table if not exists public.search_logs (
    id bigint generated always as identity primary key,
    user_id uuid null,
    query text not null,
    translation_id uuid,
    response jsonb,
    created_at timestamptz default now()
);
```
행 수준 보안(RLS)로 관리자만 열람, Edge Function에서 삽입 시 `query`는 AES 암호화/토큰화 권장.

## 6. 자연어 인터페이스 UX
- 검색 페이지에 "정확도/포괄성" 토글 제공 (full-text vs semantic)
- LLM 답변 옆에 "근거 보기" 버튼으로 구절 펼치기
- 응답 캐싱: 질의+번역별 Redis key, 5분 TTL

## 7. 비용 관리
- 임베딩 미리 계산(야간 배치) → 실시간 질의 비용 최소화
- LLM 호출은 하위 모델(GPT-4o-mini 등) 사용, 필요한 경우에만 실행

이 설계를 기반으로 자연어 질의→의미 검색→LLM 요약의 파이프라인을 구현할 수 있습니다.
