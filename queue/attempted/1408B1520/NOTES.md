
## 2r-uct3 (claude), 2026-12-22 03:57:12Z

# 0x1408B1520 — two-storage view "each": copy the 16-byte value at +0x70 of the second storage's record to *out

Best source: candidate.cpp (335 bytes, same length; register assignment).

- View {first storage, second storage, ?, leading storage}. Storage (EnTT-style): sparse pages +0x08/+0x10,
  packed entities +0x20/+0x28 (uint32), records +0x38 (0xD0 bytes each); Contains/SparseRef as in 0x1407082A0.
- Pass 1 when second == leading: n from size down to 1; if first->Contains(dense[n-1]) *out = records[n-1].value.
  Pass 2 when first == leading: if second->Contains(e) *out = second->records[second->SparseRef(e)].value.
- The size must be `leading ? storage->Size() : 0` to keep the original's null test and size source.
- Remaining: original keeps out in rdx and the count in r8, the view in rdi; ours moves out to rsi.
  Tried reference out, inline Contains argument, reference locals.
- Family: register assignment.
