
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:46:26

# 0x140C0FD50 (2r-l7c7)
Hash map lookup by a global 64-bit key (g_000000014199B788): fmix64 hash, bucket = hash & (count at +0x38 - 1),
buckets at +0x40, walk next (+0) until key (+8) matches, return value (+0x10); no not-found check.
Same instructions as retail, but in a different order: retail loads the bucket count right after the first imul
and leaves the search loop unrotated (`cmp r9,[rax+8]; je; mov rax,[rax]; jmp`). Ours loads the count after the
second imul and rotates the loop. Tried: mask on either side, mask in a local, while/for(;;) loops, key on
the left. Looks like PGO block layout. The twin is 0x140C0FDC0 / 0x140C0FD50 (only the global differs).

## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:32:05

Second attempt (2r-c2b4). Tried four more loop forms: for(;;) with the return inside, a goto loop, mask and
bucket array in locals, while(pNode) with break. MSVC rotates the loop every time (`mov rax,[rax]; cmp; jne`
at the bottom) and loads the bucket count after the second imul. The retail body keeps the loop unrotated
(`cmp r9,[rax+8]; je; mov rax,[rax]; jmp`) and loads the count early, which is how MSVC lays out code compiled
for size: likely PGO marked this family cold and optimised it for size. If the owner can confirm that cold PGO
functions were built /O1-style, the whole family (0x140C0FD50, 0x140C0FDC0, 0x140C0FFE0, 0x140C19B30,
0x140C19D90, 0x140C20BA0, 0x140C316C0, 0x140C38D20, 0x140C57B10, only the key global differs) needs matcher
support rather than another source form.
