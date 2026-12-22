
## 2r-6yyw (claude), 2026-12-22 12:06:17Z

# 0x1407FC070

Unlinks a node's two counted links without recursion: walks the chain through +0x18, then the chain through +0x10,
clearing each node's links (ref assign 0x14061D0E0). candidate.cpp has the right structure (a reference to the next
link taken before the copy, so its address stays in a register); the remaining difference is register allocation:
ours hoists the -1 for the release's `lock xadd` into a callee-saved register (edi), which shifts rsi/rdi/r14 and the
stack slots; the original reloads `mov eax, -1` at each release. An _InterlockedExchangeAdd release does the same.
