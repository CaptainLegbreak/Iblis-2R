
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:42:51

# 0x140C19B30 notes (2r-l4k9)

Hash map lookup keyed by the global g_000000014199C838: bucket = MurmurHash3 fmix64(key) & (nBuckets@0x38 - 1),
buckets at 0x40, nodes {pNext, nKey@8, pValue@0x10}; walks the chain until the key matches (no null check) and returns
the value. Logic is certain; best.cpp is 110 B vs 102.
Differences: the original loads nBuckets right after the first multiply (scheduling) and keeps the chain walk
unrotated (`cmp; je; mov rax,[rax]; jmp`), where ours rotates it and duplicates the compare. That layout looks like
profile-guided (PGO) block placement. Tried: compound and expression forms of the mixer, mask computed first,
key on the left of the compare, while and for(;;) walks.

## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:32:18

Second attempt (2r-c2b4). Tried four more loop forms: for(;;) with the return inside, a goto loop, mask and
bucket array in locals, while(pNode) with break. MSVC rotates the loop every time (`mov rax,[rax]; cmp; jne`
at the bottom) and loads the bucket count after the second imul. The retail body keeps the loop unrotated
(`cmp r9,[rax+8]; je; mov rax,[rax]; jmp`) and loads the count early, which is how MSVC lays out code compiled
for size: likely PGO marked this family cold and optimised it for size. If the owner can confirm that cold PGO
functions were built /O1-style, the whole family (0x140C19B30, 0x140C0FDC0, 0x140C0FFE0, 0x140C19B30,
0x140C19D90, 0x140C20BA0, 0x140C316C0, 0x140C38D20, 0x140C57B10, only the key global differs) needs matcher
support rather than another source form.
