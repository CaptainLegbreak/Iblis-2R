
## 2026-12-14 — type-id dispatch family 0x1405CA100..0x1405CA700 (7x 139 B)
No Codex twin, no D2MOO ref, and NO verified function anywhere calls 0x1405DFBC0
or 0x1401B4F60 (checked markers across queue/matched) — this subsystem is unexplored.
Trace of 0x1405CA100 (siblings differ only in the two small int constants / the typeid):
  args (rcx,rdx,r8,r9); zero-inits a 0x18-byte local struct at [rsp+0x18].
  call [rdi]  -> virtual thru obj's slot-0 fnptr: (*rdi)(8, rcx, &local)   [ecx=8]
  call 0x1405DFBC0 ; call 0x1405DFBC0  -> two type-id reads (int counter++ idiom)
  cmp [rsp+0x24], eax ; jne skip      -> compare local-struct+4 vs 2nd type id
  if eq: rax=[rdi]; (*rdi)(4, rdi, 0); rbx=result   [ecx=4, r8d=0]
  skip: tail-ish call 0x1401B4F60(rbx, rdx_arg2, r8_arg3, r9_arg4); return its rax.
0x1405DFBC0 is verified: int(){ static int id = g_141F6C978++; return id; } — a
templated type_index. So slot-0 vfunc + type-id compare = a type-checked downcast/
visitor. 0x1401B4F60 is unverified (I may define its prototype); its own body does
[rcx+0x68] vs [rcx+0x70] list-walk. Needs // iblis: std:c++17 (virtual load order).
Released untried — handing to a lane with a reference for this idiom.
