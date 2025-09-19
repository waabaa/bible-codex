import Link from "next/link";

const roadmapItems = [
  {
    title: "데이터 이관",
    description: "기존 번역본, 사전, 찬송가 데이터를 Supabase로 이전합니다.",
    href: "/docs/data-migration"
  },
  {
    title: "검색 엔진",
    description: "전문 검색과 임베딩 기반 자연어 검색을 위한 인덱스를 구성합니다.",
    href: "/docs/search"
  },
  {
    title: "필사 모듈",
    description: "사용자별 진행도와 통계를 제공하는 필사 기능을 구현합니다.",
    href: "/docs/transcription"
  }
];

export default function HomePage() {
  return (
    <main style={{ padding: "3rem", maxWidth: 960, margin: "0 auto" }}>
      <section>
        <h1 style={{ fontSize: "2.5rem", marginBottom: "1rem" }}>FaithHub 프로젝트</h1>
        <p style={{ fontSize: "1.1rem", lineHeight: 1.6 }}>
          Supabase와 자연어 처리를 활용해 성경 관련 자료를 안전하게 관리하고,
          허가된 사용자에게 맞춤형 학습 경험을 제공하는 플랫폼입니다.
        </p>
      </section>

      <section style={{ marginTop: "2.5rem" }}>
        <h2 style={{ fontSize: "1.6rem", marginBottom: "1.2rem" }}>다음 단계</h2>
        <div style={{ display: "grid", gap: "1rem", gridTemplateColumns: "repeat(auto-fit, minmax(220px, 1fr))" }}>
          {roadmapItems.map((item) => (
            <article key={item.title} style={{ padding: "1.4rem", borderRadius: "0.8rem", background: "#fff", boxShadow: "0 8px 24px rgba(15, 23, 42, 0.06)" }}>
              <h3 style={{ marginTop: 0, marginBottom: "0.6rem", fontSize: "1.2rem" }}>{item.title}</h3>
              <p style={{ marginBottom: "1rem", color: "#475569", lineHeight: 1.5 }}>{item.description}</p>
              <Link href={item.href} style={{ color: "#2563eb", fontWeight: 600 }}>
                진행 보기 →
              </Link>
            </article>
          ))}
        </div>
      </section>
    </main>
  );
}
