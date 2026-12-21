
## 2r-8hy5 (claude), 2026-12-21 04:16:50Z

# 1413CA650 — lite ByteSize: two optional uint32 (0x38, 0x3C), optional uint64 (0x40), unknown bytes, cache total

Key: define VarintSize64 (0x140A6BCC0, body from queue/matched/14075A570) as `static __declspec(noinline)` in the
unit so this, the total and the bits stay in volatile registers across the call (no saves), as in the original.
Best: candidate.cpp (183 vs 190). Left: our compiler folds each field's `1 +` into the size constants (2..6);
the original computes the size (1..5) and adds the tag byte with a separate `inc`. Tried `nTotal = nTotal + 1 +`,
a size local, size_t-typed size or total.
