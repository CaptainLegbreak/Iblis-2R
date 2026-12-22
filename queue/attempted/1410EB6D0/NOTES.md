
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:03:59Z

# 0x1410EB6D0 (twin 0x141118DC0, signal at +0 instead of +0x58): Signal::Connect: an empty callback gives an empty
# connection (vtable 0x141798A38 only); otherwise under the lock at signal+0x28 take id = nNextId++, move the
# callback into an Entry_1410ECA30 (0x14006B8F0), emplace it in the id map (verified 0x1410ECA30), destroy the moved-
# from callback, unlock, and return {vtable 0x1417BD5B0, signal, id}

candidate.cpp: everything matches up to the last stores. Needed: the empty test as `!slot.Get()` (bit test, then
`test [r8],-2`; a bitfield test folds to `cmp [r8],1`). Left: the original stores the handle (movups [rbx+8]) before
the vtable and restores r14/rbp after both; ours stores the vtable first and restores r14/rbp in between.
Tried: plain field stores, a constructor setting the vtable after the handle, the connect as an inline helper.
