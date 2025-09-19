-- 초기 스키마 정의
create extension if not exists "uuid-ossp";
create extension if not exists "pgcrypto";
create extension if not exists "pg_trgm";
create extension if not exists vector;

create schema if not exists security;

create table if not exists public.translations (
    id uuid primary key default uuid_generate_v4(),
    code text not null unique,
    language text not null,
    title text not null,
    description text,
    copyright_notice text,
    is_active boolean not null default true,
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now()
);

create table if not exists public.scriptures (
    id bigint generated always as identity primary key,
    translation_id uuid not null references public.translations(id) on delete cascade,
    book text not null,
    chapter int not null,
    verse int not null,
    content text not null,
    content_normalized tsvector,
    content_embedding vector(1536),
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now(),
    unique (translation_id, book, chapter, verse)
);

create table if not exists public.commentaries (
    id bigint generated always as identity primary key,
    title text not null,
    content text not null,
    source text,
    metadata jsonb default '{}'::jsonb,
    content_embedding vector(1536),
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now()
);

create table if not exists public.hymns (
    id bigint generated always as identity primary key,
    number int not null,
    title text not null,
    lyrics text not null,
    lyrics_normalized tsvector,
    music_sheet_path text,
    audio_path text,
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now(),
    unique (number)
);

create table if not exists public.glossary_entries (
    id uuid primary key default uuid_generate_v4(),
    term text not null,
    definition text not null,
    aliases text[] default array[]::text[],
    category text,
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now()
);

create table if not exists public.user_profiles (
    id uuid primary key,
    display_name text,
    role text not null default 'member',
    church text,
    settings jsonb default '{}'::jsonb,
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now(),
    constraint fk_user_profiles_auth foreign key (id) references auth.users(id) on delete cascade
);

create table if not exists public.notes (
    id bigint generated always as identity primary key,
    user_id uuid not null,
    entry_type text not null check (entry_type in ('scripture','commentary','hymn','glossary')),
    entry_id bigint not null,
    content text not null,
    is_private boolean not null default true,
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now()
);

create table if not exists public.transcription_sessions (
    id bigint generated always as identity primary key,
    user_id uuid not null,
    translation_id uuid not null references public.translations(id) on delete cascade,
    book text not null,
    chapter int not null,
    progress jsonb default '{}'::jsonb,
    started_at timestamptz not null default now(),
    completed_at timestamptz,
    constraint fk_transcription_user foreign key (user_id) references auth.users(id) on delete cascade
);

create table if not exists public.audit_logs (
    id bigint generated always as identity primary key,
    user_id uuid,
    action text not null,
    target jsonb,
    ip_address inet,
    metadata jsonb default '{}'::jsonb,
    created_at timestamptz not null default now()
);

create table if not exists security.roles (
    id uuid primary key default uuid_generate_v4(),
    name text unique not null,
    description text,
    created_at timestamptz not null default now()
);

create table if not exists security.permissions (
    id uuid primary key default uuid_generate_v4(),
    name text unique not null,
    description text,
    created_at timestamptz not null default now()
);

create table if not exists security.role_permissions (
    role_id uuid references security.roles(id) on delete cascade,
    permission_id uuid references security.permissions(id) on delete cascade,
    primary key (role_id, permission_id)
);

create table if not exists security.user_roles (
    user_id uuid references auth.users(id) on delete cascade,
    role_id uuid references security.roles(id) on delete cascade,
    primary key (user_id, role_id)
);

create or replace function public.update_timestamp()
returns trigger language plpgsql as $$
begin
  NEW.updated_at = now();
  return NEW;
end;
$$;

create trigger trg_translations_updated
before update on public.translations
for each row execute procedure public.update_timestamp();

create trigger trg_scriptures_updated
before update on public.scriptures
for each row execute procedure public.update_timestamp();

create trigger trg_commentaries_updated
before update on public.commentaries
for each row execute procedure public.update_timestamp();

create trigger trg_hymns_updated
before update on public.hymns
for each row execute procedure public.update_timestamp();

create trigger trg_glossary_entries_updated
before update on public.glossary_entries
for each row execute procedure public.update_timestamp();

create trigger trg_user_profiles_updated
before update on public.user_profiles
for each row execute procedure public.update_timestamp();

create trigger trg_notes_updated
before update on public.notes
for each row execute procedure public.update_timestamp();

create trigger trg_transcription_sessions_updated
before update on public.transcription_sessions
for each row execute procedure public.update_timestamp();

-- 인덱스 구성
create index if not exists idx_scriptures_translation_book_chapter on public.scriptures (translation_id, book, chapter);
create index if not exists idx_scriptures_tsv on public.scriptures using gin (content_normalized);
create index if not exists idx_scriptures_embedding on public.scriptures using hnsw (content_embedding vector_cosine_ops);

create index if not exists idx_commentaries_tsv on public.commentaries using gin (to_tsvector('simple', content));
create index if not exists idx_commentaries_embedding on public.commentaries using hnsw (content_embedding vector_cosine_ops);

create index if not exists idx_hymns_tsv on public.hymns using gin (lyrics_normalized);

-- 기본 권한/역할 더미 데이터
insert into security.roles (name, description)
values ('admin', '최고 관리자'), ('editor', '콘텐츠 편집자'), ('member', '승인 사용자'), ('guest', '체험 사용자')
on conflict (name) do nothing;

insert into security.permissions (name, description)
values
  ('manage_users', '사용자 및 권한 관리'),
  ('import_content', '콘텐츠 업로드 및 수정'),
  ('view_restricted_content', '제한 콘텐츠 열람'),
  ('use_transcription', '필사 기능 사용')
on conflict (name) do nothing;

-- 역할별 기본 권한 매핑
insert into security.role_permissions (role_id, permission_id)
select r.id, p.id
from security.roles r
join security.permissions p on (
    (r.name = 'admin') or
    (r.name = 'editor' and p.name in ('import_content','view_restricted_content','use_transcription')) or
    (r.name = 'member' and p.name in ('view_restricted_content','use_transcription')) or
    (r.name = 'guest' and p.name = 'use_transcription')
)
on conflict do nothing;

-- RLS 정책은 별도 스크립트에서 정의 예정
