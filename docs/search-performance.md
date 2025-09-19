# 검색 속도 최적화 가이드

## 1. 핵심 지표
- **Full-text 질의**: 50 ms 이내 (평균) 목표
- **Semantic 질의**: 80 ms 이내 (임베딩 생성 제외)
- **엔드투엔드**(Edge Function + DB + 네트워크): < 100 ms

### 1.1 현재 측정치 (2025-09-18, 로컬 vs Supabase Pooler)
- `scripts/compare_search_speed.py` 실행 결과 
  - **SQLite FTS (로컬)**: 0.16~0.80 ms (평균) — `태초`, `사랑`, `faith`, `love`
  - **Supabase RPC (Pooler 6543)**: 66.95~140.79 ms (평균)
- `.env.local`에 `SEARCH_USE_SQLITE=1`을 설정하면 Next.js API가 로컬 SQLite FTS를 직접 참조하고, 의미 검색 모드는 자동으로 full-text로 대체된다.
- 결론: 로컬 캐시/FTS를 적극 활용하고, Supabase RPC는 결과 검증 및 캐싱 미스 처리용으로 보조.

## 2. 인덱스 및 파티셔닝
- 기존 GIN 인덱스(`idx_scriptures_tsv`), HNSW 인덱스(`idx_scriptures_embedding`) 유지.
- 인기 번역본은 `translation_id` 별 composite 인덱스 추가:
  ```sql
  create index if not exists idx_scriptures_translation_chapter
      on public.scriptures (translation_id, book, chapter);
  ```
- Footnote/변형 텍스트는 `public.scripture_variants`에 저장하고, 필요 시 materialized view로 합쳐서 조회.

## 3. 캐시 전략
1. **Edge Function 레벨**
   - Deno `serve` + LRU 메모리 캐시(쿼리 문자열 → 결과) 30초 TTL.
   - 빈도가 높은 절 검색은 Redis(Upstash 등)로 확장.
   - `apps/web/data/prewarm-queries.json` + `scripts/update_prewarm_queries.py`를 이용해 Supabase 로그/외부 트렌드 기반으로 사전 워밍.
2. **클라이언트 레벨**
   - Next.js App Router + React Query로 1~5분 캐시.
3. **정적 결과 캐싱**
   - 즐겨찾기/자동완성 → Supabase Storage에 JSON 저장 후 CDN 캐시.

## 4. 예시 Edge Function (full-text)
```ts
// supabase/functions/search-fulltext/index.ts
import { createClient } from '@supabase/supabase-js'
import { serve } from 'https://deno.land/std@0.224.0/http/server.ts'

const supabaseUrl = Deno.env.get('SUPABASE_URL')!
const serviceKey = Deno.env.get('SUPABASE_SERVICE_ROLE_KEY')!
const supabase = createClient(supabaseUrl, serviceKey)

serve(async (req) => {
  const { query, translationCode = 'H1_GAE', limit = 20 } = await req.json()
  const { data, error } = await supabase.rpc('search_scriptures', {
    p_query: query,
    p_translation_code: translationCode,
    p_limit: limit,
  })
  if (error) return new Response(error.message, { status: 400 })
  return new Response(JSON.stringify(data), { headers: { 'Content-Type': 'application/json' } })
})
```

### RPC 예시
```sql
create or replace function public.search_scriptures(
  p_query text,
  p_translation_code text,
  p_limit integer default 20
)
returns table(
  book text,
  chapter integer,
  verse integer,
  content text,
  rank real
)
language sql stable as $$
  select s.book, s.chapter, s.verse, s.content,
         ts_rank_cd(s.content_normalized, plainto_tsquery('simple', p_query)) as rank
    from public.scriptures s
    join public.translations t on t.id = s.translation_id
   where t.code = p_translation_code
     and s.content_normalized @@ plainto_tsquery('simple', p_query)
   order by rank desc
   limit coalesce(p_limit, 20);
$$;
```

## 5. pgvector 기반 의미 검색 (Supabase Edge)
```ts
// supabase/functions/search-semantic/index.ts
import { createClient } from '@supabase/supabase-js'
import { createEmbedding } from 'https://esm.sh/@supabase/openai@1.3.4'

serve(async (req) => {
  const { query, translationCode = 'H1_GAE', limit = 20 } = await req.json()
  const embedding = await createEmbedding({
    apiKey: Deno.env.get('OPENAI_API_KEY')!,
    model: 'text-embedding-3-large',
    input: query,
  })
  const supabase = createClient(Deno.env.get('SUPABASE_URL')!, Deno.env.get('SUPABASE_SERVICE_ROLE_KEY')!)
  const { data, error } = await supabase
    .rpc('search_semantic', {
      p_translation_code: translationCode,
      p_query_embedding: embedding.data[0].embedding,
      p_limit: limit,
    })
  if (error) return new Response(error.message, { status: 400 })
  return new Response(JSON.stringify(data), { headers: { 'Content-Type': 'application/json' } })
})
```

RPC:
```sql
create or replace function public.search_semantic(
  p_translation_code text,
  p_query_embedding vector(1536),
  p_limit integer default 20
)
returns table(book text, chapter integer, verse integer, content text, distance real)
language sql stable as $$
  select s.book, s.chapter, s.verse, s.content,
         1 - (s.content_embedding <#> p_query_embedding) as similarity
    from public.scriptures s
    join public.translations t on t.id = s.translation_id
   where t.code = p_translation_code
   order by s.content_embedding <#> p_query_embedding
   limit coalesce(p_limit, 20);
$$;
```

## 6. Materialized View + 자동 갱신
- 인기 구절 목록을 Materialized View에 저장하고, Supabase Scheduled Function으로 30분 간격 갱신.
```sql
create materialized view if not exists public.mv_frequent_verses as
select translation_id, book, chapter, verse, count(*) as hits
  from public.search_logs
 group by translation_id, book, chapter, verse;

create or replace procedure public.refresh_mv_frequent_verses()
language sql as $$
  refresh materialized view concurrently public.mv_frequent_verses;
$$;
```
Supabase Scheduled Task → `select public.refresh_mv_frequent_verses();`

## 7. Client Side (Next.js) 예시
```ts
// apps/web/app/api/search/route.ts
import { createServerClient } from '@supabase/auth-helpers-nextjs'

export async function POST(req: Request) {
  const body = await req.json()
  const supabase = createServerClient({
    supabaseUrl: process.env.NEXT_PUBLIC_SUPABASE_URL!,
    supabaseKey: process.env.SUPABASE_SERVICE_ROLE_KEY!,
  })
  const { data, error } = await supabase.functions.invoke('search-fulltext', {
    body,
  })
  if (error) return new Response(error.message, { status: 500 })
  return Response.json(data)
}
```

---
이 가이드를 토대로 캐시·인덱스·Edge Function을 조합하면 100ms 이내 검색을 달성할 수 있습니다.

## 8. 찬송가 검색
- `public.hymns` 테이블에 558곡을 적재 (`scripts/etl/import_hymns.py`).
- 함수 `public.search_hymns(p_query, p_limit, p_offset)`는 전문 검색 + 부분 일치 fallback 제공.
- `/api/search`는 “전체” 모드에서 한글 질의 시 찬송가 섹션을 함께 반환하며, 5개 기본 노출 후 “더보기”로 10개씩 페이지네이션합니다.
