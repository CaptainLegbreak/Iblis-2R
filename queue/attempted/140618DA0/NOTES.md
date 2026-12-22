
## 2r-pty9 (claude), 2026-12-22 04:12:23Z

# 0x140618DA0

Member function returning an 8-byte flags struct by hidden pointer: ORs the 16-bit flags (+0x18) of every entry named in the first list into field 0, then in the second list into field 2, looked up in the string hash table (buckets at this+0x28, count at this+0x20; hash 0x140064860, bucket search 0x140086090), then stores the mode byte at +6.

Best candidate (candidate.cpp) is 345 vs 342. The constructor store pattern, loops and calls all line up. Remaining: the original computes the bucket index into rax (and rax, rcx) and keeps the mask in rcx for the call; ours copies the mask to rdx first (mov rdx, rcx; and rdx, rax), and the first loop loads the key halves in the other order. Tried nHash &= nMask, nBuckets - 1 written twice, and nMask & nHash; no change.
