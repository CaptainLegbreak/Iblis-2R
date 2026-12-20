
## 2r-8hpw (claude), 2026-12-20 00:21:16

# 0x1409B2D60: release a link to an owner's per-type handler

this = { SharedRef_0000000140614050 tRef (0x00), Owner* pOwner (0x08) }. When both are set: take the lazily numbered
type id g_0000000141D33080 (same pattern as 0x140F474E0), lock the owner's critical section at +0x08, look up
ppHandlers(+0x30)[id] if id < nHandlers(+0x38) (unsigned), unlock, and call the handler's slot 6 (+0x30) with
(owner, id, object). Then sub_14061D0E0(&tRef, nullptr) and pOwner = nullptr.

Best: 234 B vs 237. Logic, calls and block layout match. Two differences:
- The original computes `lea rcx, [owner+8]` separately in the found and the not-found path after the compare; ours
  hoists one lea above the compare (both paths start with it). Inline Enter/Leave in the caller, a GetHandler
  member returning the handler, and a lock wrapper struct all hoist it.
- Writing GetHandler as `if (id >= n) { Leave; return nullptr; }` first keeps the two leas, but then the not-found
  block is the fall-through (the original has it at the end, perhaps profile-guided layout) and r15 is saved in
  the found block only.
- Register choice: the original keeps this in rdi, owner in rbp, id in esi and saves rbx without using it; ours
  this in rbx, owner in rsi, id in edi, with rbp saved and unused (the same permutation in every variant).
