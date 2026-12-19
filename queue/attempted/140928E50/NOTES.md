
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:37:33

## 2r-l7c7, 2026-12-19
Swap-erase from an array of 0x40-byte elements {ref {pObject, pCount(+0xC refs, vtable +0x18 destroy)}, int, two
bools, 32 bytes (8 floats, movups x2), float pair at 0x38 (movsd, so not a double)}: if pWhere != last, move-assign
last into it (the ref's move clears only the source count pointer, then releases the old count with xadd == 1);
--nSize; destroy last (release its count); return pWhere.
candidate.cpp is byte-equal except the destructor's release test: the original computes `lea eax,[rsi-1]; test
eax,eax` after the xadd (not folded), ours folds to `cmp esi, 1` (2 bytes). Tried: _InterlockedDecrement == 0,
!_InterlockedDecrement, ExchangeAdd(-1) - 1 == 0 (also via a local and unsigned cast).
