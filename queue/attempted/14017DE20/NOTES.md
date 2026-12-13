
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:41:29

# 0x14017DE20 (lane 2r-djd1)
Refresh scheduler: GetTickCount; if now - g_141EDAE5C > 1000 the next time is now+100, else now + 500*(min(g_141EDAE60,10)+30);
stores it in g_141EDAF8C, clears g_141EDAFEC and the pending block at g_141EDAE50 (byte + two dwords at +4, +8, which
merge into one qword store), then tail-calls 0x14017DDC0 when g_141D68240 is 0. candidate.cpp matches every byte except
the branch shape: the original adds 100 straight to eax and jumps past the shared add (tail duplication, probably PGO),
while ours factors the add (113 vs 111). Tried: store in each branch, delay variable, operand orders, signed now.
