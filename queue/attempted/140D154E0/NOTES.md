
## 2r-l37k (claude), 2026-12-24 07:39:21Z

# 0x140D154E0 string map insert(const pair&): near miss (2r-l37k)

candidate.cpp has the shape of 0x140914310 (FindLink, Inserted/Iterator built by constructors, `const bool&`), with the
pair {16-byte-buffer string at 0x00 copied by 0x14005CDA0, 8-byte-element array at 0x28 copied by 0x140095460}, node 0x48,
allocator called through a loaded function pointer (`call r9`), and the load-factor test inline.

Every instruction, the frame (0x30, home saves of rdx/r8, hash in the r9 home slot), block order and the lazy save at
[rsp+0x28] match. Only the register choice differs, as one consistent rotation:
- ours: this r14, value rsi, key size / new node rbp (lazily saved), key data rdi
- image: this rsi, value rbp, key size / new node r14 (lazily saved), key data rdi
That makes the encodings 3 bytes shorter (474 vs 477).

Tried without effect: aggregate or member-by-member results (those also tail-merge the result stores), FindLink as a helper
or open loop in four forms, BucketOf forms, `&ppBuckets[n]` vs `ppBuckets + n`, CompareText forms, `Pair` placement new vs
Node constructor, non-inline constructors, Grow() helper vs inline test, `++nSize` placement, `bool` vs `const bool&`,
a `const Text& tKey` local, named pFound. Note 0x140914310's own image allocates like ours (this r14, value rsi), so the
difference is likely in a type or callee shape not visible here.
equiv.py stops at the indirect allocator call (not filed).
