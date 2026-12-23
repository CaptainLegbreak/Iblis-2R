# 0x140B1B960 small-buffer callable move assignment

Best: candidate.cpp, same length, 3 bytes differ (one register: the heap tag `pWhere | 1` is built in rcx, the original uses rdx).

What fixed the rest:
- `// iblis: eh:sc`, operator= noexcept.
- Body is `Destroy(); MoveFrom(tOther); return *this;` with MoveFrom an inline noexcept member; that puts the single EH
  state boundary (the nop) after the first destroy and none at the end.
- The steal path ("too big or over-aligned and already on the heap") and the no-layout path share one tail:
  `nTagged = (uintptr)tOther.Get() | 1; tOther.nTagged = 1;`, so write the condition as
  `bValid && !((size > 0x28 || align > 8) && tOther.bOnHeap)`.
- Copy the size into a local inside the valid block so it lives in rbp across the allocator call.

Tried for the last register, none changed it: tag built before the compare, `this != pWhere`, `1 | p`, a SetHeap
helper, an Allocate helper, Function* typed pWhere, a virtual allocator interface, pWhere defaulting to this.

## 2r-5d28 (claude), 2026-12-23 05:50:02Z

3 bytes, the heap tag pWhere|1 is built in rcx, original rdx. Also tried: 17 ways to store the tag (setter, tagged struct, bitfield, pointer + 1, or in two steps), 6 forms of the compare, noalias callees, 660 asmclimb trials: no change.
