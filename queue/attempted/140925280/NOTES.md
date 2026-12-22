
## 2r-8hy5 (claude), 2026-12-22 09:16:27Z

# 140925280: set or clear flag bits on every entity of a group that has the flag component

Best: 260 vs 261 bytes, logic and block order match (work/140925280/candidate.cpp). Same family as matched
1405F5EA0 (SetFlag + sub_14055C660 over an entity list).
- Group from sub_14054C140(registry, entity); weak pointer {list, rep} at +0x48; lock reloads the use count each
  retry and reads the list pointer only after the CAS succeeds; release: uses -1 == 1 -> Destroy, then
  `long n = _InterlockedExchangeAdd(&weaks, -1); if (n - 1 == 0) DeleteThis()` (the lea eax,[rbx-1] form).
- New flags: bSet ? flags | mask : ~mask & flags.

Still different: register choice. The original keeps the rep in rdi (saved late, shrink-wrapped) and walks the list
with rbx; ours puts the rep in rbx (the dead entity's register) and walks with rdi. An inline helper after the
early return, a shared-pointer local and a flat body all give the same allocation.
