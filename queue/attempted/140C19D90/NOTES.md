
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:46:57

# 0x140C19D90 (lane 3, 2r-djd1)

Hash-map lookup of one fixed key (global 0x14199CD18, likely a type id): murmur3 fmix64 of the key, bucket =
ppBuckets[(nBucketCount@0x38 - 1) & hash] (ppBuckets@0x40), walk nodes {pNext, nKey, pValue} until the key
matches, return pValue. Same body in 0x140C316C0, 0x140C0FFE0, 0x140C38D20, 0x140C20BA0 and 0x140C19D90 (only the key global differs).

Logic and size class match; the bytes differ in two places that look like PGO layout/scheduling:
1. the original loads nBucketCount and does the dec right after the first multiply (we load it after the
   second multiply), and the last xor-shift lands in rdx instead of rcx;
2. the original's search loop is not rotated (cmp; je out; mov rax,[rax]; jmp back), ours is rotated with
   an aligned loop body (110 vs 102 bytes).
Tried while/for(;;)/goto loops, mask computed first, the canonical fmix64 form.
