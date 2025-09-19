"""본문 임베딩을 생성하여 pgvector 컬럼을 채우는 스크립트.

사용 전 준비:
1. `pip install openai psycopg[binary]` (가상환경 권장)
2. 환경 변수 설정
   export SUPABASE_PROJECT_REF="qablqnletqerbeplogze"
   export SUPABASE_DB_PASSWORD="<db-password>"
   export OPENAI_API_KEY="sk-..."

주의: OpenAI API 비용이 발생하므로 배치 크기를 조정하고, 최초 실행은 소량부터 테스트하세요.
"""

from __future__ import annotations

import os
import time
from typing import List

import openai
import psycopg
from psycopg.rows import dict_row
from urllib.parse import quote_plus

PROJECT_REF = os.environ['SUPABASE_PROJECT_REF']
DB_PASSWORD = os.environ['SUPABASE_DB_PASSWORD']
OPENAI_API_KEY = os.environ['OPENAI_API_KEY']

openai.api_key = OPENAI_API_KEY

POOLER_HOST = 'aws-1-ap-northeast-2.pooler.supabase.com'
POOLER_PORT = 6543
BATCH_SIZE = int(os.environ.get('EMBED_BATCH_SIZE', '80'))
SLEEP_SECONDS = float(os.environ.get('EMBED_SLEEP', '1.0'))

conn = psycopg.connect(
    f"postgresql://postgres.{PROJECT_REF}:{quote_plus(DB_PASSWORD)}"
    f"@{POOLER_HOST}:{POOLER_PORT}/postgres?sslmode=require",
    row_factory=dict_row,
)


def fetch_batch(cursor) -> List[dict]:
    cursor.execute(
        """
        select id, content
          from public.scriptures
         where content_embedding is null
           and coalesce(nullif(trim(content), ''), null) is not null
         order by id asc
         limit %s
        """,
        (BATCH_SIZE,)
    )
    return cursor.fetchall()


def embed_texts(texts: List[str]) -> List[List[float]]:
    response = openai.Embedding.create(
        model='text-embedding-3-large',
        input=texts,
    )
    return [item['embedding'] for item in response['data']]


def main() -> None:
    total = 0
    with conn:
        with conn.cursor() as cur:
            while True:
                batch = fetch_batch(cur)
                if not batch:
                    print('임베딩이 필요한 문장이 더 이상 없습니다.')
                    break

                texts = [row['content'][:6000] for row in batch]
                embeddings = embed_texts(texts)

                for row, embedding in zip(batch, embeddings):
                    cur.execute(
                        "update public.scriptures set content_embedding = %s where id = %s",
                        (embedding, row['id'])
                    )

                total += len(batch)
                conn.commit()
                print(f"{total}개 절 업데이트 완료")
                time.sleep(SLEEP_SECONDS)

    conn.close()


if __name__ == '__main__':
    main()
