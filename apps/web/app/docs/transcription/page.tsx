export default function TranscriptionDoc() {
  return (
    <article style={{ padding: "2rem", maxWidth: 840, margin: "0 auto" }}>
      <h1>필사 모듈 설계</h1>
      <p>
        사용자가 선택한 번역본과 본문을 타이핑하며 필사하고, 오타 검수와 진행도를 추적합니다.
      </p>
      <section>
        <h2>핵심 기능</h2>
        <ul>
          <li>본문 선택(번역본/책/장/절 범위)</li>
          <li>실시간 오타 검출 및 교정 제안</li>
          <li>진행도, 소요 시간, 묵상 노트 저장</li>
          <li>필사 완료 인증서/배지 시스템</li>
        </ul>
      </section>
      <section>
        <h2>기술 메모</h2>
        <ul>
          <li>Edge Function으로 진행도 API 구성</li>
          <li>Web Worker를 사용한 오타 비교 알고리즘(레벤슈타인 거리)</li>
          <li>사용자 데이터는 RLS 정책으로 보호</li>
        </ul>
      </section>
    </article>
  );
}
