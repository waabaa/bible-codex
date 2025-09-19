-- Scripture variants RLS
alter table public.scripture_variants enable row level security;

create policy "variant_select" on public.scripture_variants
for select using (
  auth.role() = 'service_role'
  or (
    auth.role() = 'authenticated'
    and exists (
      select 1 from security.user_roles ur
      join security.role_permissions rp on rp.role_id = ur.role_id
      join security.permissions p on p.id = rp.permission_id
      where ur.user_id = auth.uid()
        and p.name in ('view_restricted_content')
    )
  )
);

create policy "variant_manage" on public.scripture_variants
for all to authenticated
using (
  exists (
      select 1 from security.user_roles ur
      join security.role_permissions rp on rp.role_id = ur.role_id
      join security.permissions p on p.id = rp.permission_id
      where ur.user_id = auth.uid()
        and p.name in ('import_content')
  )
)
with check (
  exists (
      select 1 from security.user_roles ur
      join security.role_permissions rp on rp.role_id = ur.role_id
      join security.permissions p on p.id = rp.permission_id
      where ur.user_id = auth.uid()
        and p.name in ('import_content')
  )
);
