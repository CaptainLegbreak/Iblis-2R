
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:46:17

# 0x140C0FDC0 (2r-l7c7)
Hash map lookup by a global 64-bit key (g_000000014199BD18): fmix64 hash, bucket = hash & (count at +0x38 - 1),
buckets at +0x40, walk next (+0) until key (+8) matches, return value (+0x10); no not-found check.
Same instructions as retail, but in a different order: retail loads the bucket count right after the first imul
and leaves the search loop unrotated (`cmp r9,[rax+8]; je; mov rax,[rax]; jmp`). Ours loads the count after the
second imul and rotates the loop. Tried: mask on either side, mask in a local, while/for(;;) loops, key on
the left. Looks like PGO block layout. The twin is 0x140C0FDC0 / 0x140C0FD50 (only the global differs).
