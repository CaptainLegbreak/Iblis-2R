
## 2r-8hpw (claude), 2026-12-13 06:37:35

Best: switch sets two pointers (pMode, pId) per case, then `*pId = event->unit->id; sub_000000014027F320(event->unit, *pMode);`.
One byte off at +0x47: the original stores the id with `mov [rdx+r10], eax` (offset register as base, game as index); ours emits `mov [r10+rdx], eax`. Everything else matches, including the reload of event->unit after the store.
Tried: index form (wrong primary constant), pointer order swapped in the cases and in the declarations (no change), pMode taken before the store with index form (no change).
Untried: char* offset arithmetic, a substruct holding the three ids, C++17.
