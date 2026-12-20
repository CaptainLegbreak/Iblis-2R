
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:56:11

# 0x140CA8080: destroy the shared-entry queue (blz deque of 16-byte refcounted entries, 8 per block)

Candidate is right in logic and nearly in shape: release each live entry (pRep local; uses then weaks with
lock xadd), free each block, tail-free the block map. Same Entry/Queue types as the verified 0x140CA7FF0.

Left: retail copies the running index into rbx before the loop and again at the latch (inc rdi; mov rbx,rdi),
ours copies it at the loop top, which shifts the loop alignment padding (81 bytes differ from +0x27, all
the same instructions). Tried a local end, a deque iterator, a while loop, an entry pointer local and the
sibling's weak-count form.
