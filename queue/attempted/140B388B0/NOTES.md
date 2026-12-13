
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:19:41

# 0x140B388B0 notes (lane 2r-l4k9)
Takes the lock at +0x38 via 0x140B2C8B0 (returns the lock word, or null when this thread already holds it),
adds a reference (lock xadd +1 at +8 when the object is non-null), calls 0x140B38930(pObject, bValue),
clears the lock word if it was taken, then drops the reference (xadd -1 == 1 -> vtable slot 1).
best.cpp (lk1) has the right logic but is 138 vs 119 bytes: our build keeps &pObject->nRefs in rdi
(with `mov edi,8` on the null path) and needs rbp as a fourth saved register; the original addresses [rbx+8] directly.
Tried: RAII reference holder, separate reference copy, address via char* cast, a split release. All keep the lea.
