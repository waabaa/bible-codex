-- RLS 설정
alter table public.translations enable row level security;
alter table public.scriptures enable row level security;
alter table public.commentaries enable row level security;
alter table public.hymns enable row level security;
alter table public.glossary_entries enable row level security;
alter table public.notes enable row level security;
alter table public.transcription_sessions enable row level security;

create or replace function security.current_roles()
returns text[]
language sql stable as $$
  select coalesce(array_agg(r.name), array[]::text[])
  from security.user_roles ur
  join security.roles r on r.id = ur.role_id
  where ur.user_id = auth.uid();
$$;

-- 번역본 접근 정책
create policy "translations_access" on public.translations
for select
using (
  case
    when auth.role() = 'authenticated' then true
    when auth.role() = 'service_role' then true
    else false
  end
);

-- 본문 접근 정책: 번역본 접근이 가능한 사용자인지 확인
create policy "scriptures_select" on public.scriptures
for select
using (
  auth.role() = 'service_role'
  or (
    auth.role() = 'authenticated'
    and exists (
      select 1
      from security.user_roles ur
      join security.role_permissions rp on rp.role_id = ur.role_id
      join security.permissions p on p.id = rp.permission_id
      where ur.user_id = auth.uid()
        and p.name = 'view_restricted_content'
    )
  )
);

-- 주석, 찬송가, 용어 사전도 동일 정책 재사용
create policy "commentaries_select" on public.commentaries
for select using (
  auth.role() = 'service_role'
  or (
    auth.role() = 'authenticated'
    and exists (
      select 1
      from security.user_roles ur
      join security.role_permissions rp on rp.role_id = ur.role_id
      join security.permissions p on p.id = rp.permission_id
      where ur.user_id = auth.uid()
        and p.name = 'view_restricted_content'
    )
  )
);

create policy "hymns_select" on public.hymns
for select using (
  auth.role() = 'service_role'
  or auth.role() = 'authenticated'
);

create policy "glossary_select" on public.glossary_entries
for select using (
  auth.role() in ('service_role','authenticated')
);

create policy "notes_select" on public.notes
for select using (
  auth.role() = 'service_role'
  or (auth.role() = 'authenticated' and user_id = auth.uid())
);

create policy "notes_insert" on public.notes
for insert with check (
  auth.role() = 'authenticated' and user_id = auth.uid()
);

create policy "notes_update" on public.notes
for update using (
  auth.role() = 'authenticated' and user_id = auth.uid()
) with check (
  user_id = auth.uid()
);

create policy "notes_delete" on public.notes
for delete using (
  auth.role() = 'authenticated' and user_id = auth.uid()
);

create policy "transcription_select" on public.transcription_sessions
for select using (
  auth.role() = 'service_role'
  or (auth.role() = 'authenticated' and user_id = auth.uid())
);

create policy "transcription_insert" on public.transcription_sessions
for insert with check (
  auth.role() = 'authenticated' and user_id = auth.uid()
);

create policy "transcription_update" on public.transcription_sessions
for update using (
  auth.role() = 'authenticated' and user_id = auth.uid()
) with check (user_id = auth.uid());

create policy "transcription_delete" on public.transcription_sessions
for delete using (
  auth.role() = 'authenticated' and user_id = auth.uid()
);
