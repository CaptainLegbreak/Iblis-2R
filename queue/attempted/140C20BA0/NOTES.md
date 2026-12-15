
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:46:47

# 0x140C20BA0 (lane 3, 2r-djd1)

Hash-map lookup of one fixed key (global 0x14199D2A8, likely a type id): murmur3 fmix64 of the key, bucket =
ppBuckets[(nBucketCount@0x38 - 1) & hash] (ppBuckets@0x40), walk nodes {pNext, nKey, pValue} until the key
matches, return pValue. Same body in 0x140C316C0, 0x140C0FFE0, 0x140C38D20, 0x140C20BA0 and 0x140C19D90 (only the key global differs).

Logic and size class match; the bytes differ in two places that look like PGO layout/scheduling:
1. the original loads nBucketCount and does the dec right after the first multiply (we load it after the
   second multiply), and the last xor-shift lands in rdx instead of rcx;
2. the original's search loop is not rotated (cmp; je out; mov rax,[rax]; jmp back), ours is rotated with
   an aligned loop body (110 vs 102 bytes).
Tried while/for(;;)/goto loops, mask computed first, the canonical fmix64 form.

## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:32:27

Second attempt (2r-c2b4). Tried four more loop forms: for(;;) with the return inside, a goto loop, mask and
bucket array in locals, while(pNode) with break. MSVC rotates the loop every time (`mov rax,[rax]; cmp; jne`
at the bottom) and loads the bucket count after the second imul. The retail body keeps the loop unrotated
(`cmp r9,[rax+8]; je; mov rax,[rax]; jmp`) and loads the count early, which is how MSVC lays out code compiled
for size: likely PGO marked this family cold and optimised it for size. If the owner can confirm that cold PGO
functions were built /O1-style, the whole family (0x140C20BA0, 0x140C0FDC0, 0x140C0FFE0, 0x140C19B30,
0x140C19D90, 0x140C20BA0, 0x140C316C0, 0x140C38D20, 0x140C57B10, only the key global differs) needs matcher
support rather than another source form.
