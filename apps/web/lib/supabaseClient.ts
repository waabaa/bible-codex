import { createBrowserClient, createServerClient } from "@supabase/auth-helpers-nextjs";
import { cookies } from "next/headers";
import type { CookieOptions } from "@supabase/auth-helpers-nextjs";

type SupabaseClientParams = {
  cookieOptions?: CookieOptions;
};

export const createSupabaseBrowserClient = () =>
  createBrowserClient(
    process.env.NEXT_PUBLIC_SUPABASE_URL!,
    process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY!
  );

export const createSupabaseServerClient = ({ cookieOptions }: SupabaseClientParams = {}) => {
  const cookieStore = cookies();
  return createServerClient(
    process.env.NEXT_PUBLIC_SUPABASE_URL!,
    process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY!,
    {
      cookies: {
        get: (name) => cookieStore.get(name)?.value,
        set: (name, value, options) => cookieStore.set({ name, value, ...options }),
        remove: (name, options) => cookieStore.delete({ name, ...options })
      },
      cookieOptions
    }
  );
};
