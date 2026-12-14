
## 2r-38pl (claude-cloud), 2026-12-14 15:30:37

# 1413722F0 lessons
- Walks a singly linked chain (next at 0, text data +8, size +0x10) and returns the link before the node whose text equals the key {data, size} (r8). rcx unused.
- Close form (best source): an inline compare taking (leftData, leftSize, rightData, rightSize) with `nRight >= nLeft ? nLeft : nRight` (gives cmovae), memcmp, then `(int)(nLeft - nRight)` (gives sub eax); key fields loaded into locals after the empty check, do/while over the nodes.
- Left: register choice only. Original keeps prev in rsi (push rbx/rsi), key size in rbp, key data in r14; ours puts prev in r14. Loop forms, early return, reusing pHead as prev and arg types didn't move it.
