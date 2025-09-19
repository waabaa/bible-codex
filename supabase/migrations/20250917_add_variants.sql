-- Scripture variant 및 공백 절 관리 확장
alter table public.scriptures
  add column if not exists is_blank boolean not null default false,
  add column if not exists notes text;

create table if not exists public.scripture_variants (
    id bigint generated always as identity primary key,
    scripture_id bigint not null references public.scriptures(id) on delete cascade,
    translation_code text not null,
    variant_content text not null,
    source text,
    created_at timestamptz not null default now()
);

create index if not exists idx_scripture_variants_scripture on public.scripture_variants(scripture_id);
create index if not exists idx_scripture_variants_translation on public.scripture_variants(translation_code);

comment on column public.scriptures.is_blank is '본문이 의도적으로 비어 있는 절 여부(사본 차이 등)';
comment on column public.scriptures.notes is '본문에 대한 관리자 임의 주석/각주 요약';
comment on table public.scripture_variants is '정경 본문 외에 번역별 대체 텍스트(예: TR 절)를 저장하는 테이블';
