
## 2r-8hy5 (claude), 2026-12-22 09:27:36Z

# 140F62560: check an object against its "Owner" field, the column found once by name

Best: 273 vs 265 bytes (work/140F62560/candidate.cpp).
- Function-local static (thread-safe init, guard g_141F71908, value g_141F718FC) = schema->nFirst (+0x1C) +
  index of the column named "Owner" (columns at +0x20, count +0x28, name at column+0x30; not found =
  g_141D38140); schema is g_141E0EDC0 (registry types it long long, declared here with an iblis differs line).
- Then sub_1407F65C0(this, GetFields() (vfunc +0x28)->ppFields(+0x30)[index], item) != 0.
- `memcmp("Owner", name, 5)` (constant first) gives the original's subtract form (mov reg,'Owne'; sub; then 'r' - byte);
  the other order or string_view gives cmp instead.

Still different: block layout. The original keeps the guarded init inline after the TLS epoch test (jle over it) and
uses rdi/rsi/rbx; ours moves the init block after the return and keeps this in rbx. match.py's PGO-layout pass
does not reconcile it.
