export default function DataMigrationDoc() {
  return (
    <article style={{ padding: "2rem", maxWidth: 840, margin: "0 auto" }}>
      <h1>데이터 이관 전략</h1>
      <p>
        기존 DB의 번역본, 주석, 찬송가 데이터를 Supabase로 이전하기 위한 절차를 요약합니다.
      </p>
      <ol>
        <li>소스 DB 스키마 분석 및 필드 매핑 표 작성</li>
        <li>CSV/JSON Export + 품질 검증</li>
        <li>임시 스테이징 테이블 로드 및 정규화 스크립트 실행</li>
        <li>pgvector/tsvector 업데이트, 인덱스 재생성</li>
        <li>RLS/권한 정책 최종 검증</li>
      </ol>
    </article>
  );
}
