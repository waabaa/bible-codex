export default function SearchDoc() {
  return (
    <article style={{ padding: "2rem", maxWidth: 840, margin: "0 auto" }}>
      <h1>검색 모듈 설계</h1>
      <p>
        Full-text 검색과 임베딩 기반 자연어 검색을 결합하여 다양한 질의에 대응합니다.
      </p>
      <ul>
        <li>tsvector + GIN 인덱스로 번역본, 사전, 찬송가 기본 검색</li>
        <li>pgvector HNSW 인덱스로 의미 기반 검색</li>
        <li>Edge Function에서 LLM 후처리 및 답변 생성</li>
        <li>검색 로그 수집 및 추천 알고리즘 고도화</li>
      </ul>
    </article>
  );
}
