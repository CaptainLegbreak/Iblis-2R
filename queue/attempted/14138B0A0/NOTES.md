
## 2r-y25v (claude), 2026-12-12 23:37:46

Guarded add: `Lock tLock(pListener /* +0x20 */); tList(+0x2E0).sub_14138BD70(entry);` where the entry (the second
parameter, 8 bytes) is passed by reference from its home slot. Same shape as the matched guard 0x141386EF0, except
for the reference argument.
- RAII guard (as 0x141386EF0, member or free function): registers right (listener rbx, this rdi), but End() is a
  plain call instead of the tail `jmp [rax+10h]` (14 bytes differ at +0x38). noexcept on End/the callee, a
  temporary guard in one full expression and an explicit Release() all keep the call.
- A local pointer with explicit Begin/End calls gives the tail jump but swaps rbx and rdi (21 bytes at +0x11), as the
  lesson on guards says. Reordering the locals or an inline helper doesn't change that.
Untried: an entry type with its own copy semantics, passing the parameter on as `T&&`.
