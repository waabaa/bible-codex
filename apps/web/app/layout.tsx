import type { Metadata } from "next";
import "./globals.css";

export const metadata: Metadata = {
  title: "FaithHub",
  description: "Supabase 기반 성경 콘텐츠 허브"
};

export default function RootLayout({
  children
}: {
  children: React.ReactNode;
}) {
  return (
    <html lang="ko">
      <body>{children}</body>
    </html>
  );
}
