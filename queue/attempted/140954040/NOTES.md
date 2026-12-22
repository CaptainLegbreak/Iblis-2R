
## 2r-cl07 (claude), 2026-12-22 08:47:01Z

# 0x140954040
Reserve for an array of 32-byte elements {data, count, capacity:63 | not-owned:1}: if nRequired > capacity, grows
to max(capacity + nExtra, nRequired), allocates through g_141F25B80 slot 1 (align 8), stores the capacity, moves the
elements with 0x140953A70, clears the not-owned bit and takes the block; false when the size is 0 or the
allocation fails.
candidate.cpp (grow path in an inline helper, which gives the image's shrink-wrapped rsi/rdi saves) is 197 vs 174
bytes. Left: the image passes the new block to 0x140953A70 from rax (keeping rsi as its copy, so the 0x8000... mask
goes in rcx) and restores rsi before rdi, so its false path merges into the true path's epilogue (`xor al,al; jmp`);
ours restores rdi first and duplicates the epilogue. Tried: one result flag (worse, 195 with r14), data store before
the bit clear, a member Grow, a non-void callee.
