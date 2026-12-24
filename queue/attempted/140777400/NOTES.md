
## 2r-8hy5 (claude), 2026-12-14 16:59:02

# 0x140777400
Reset: free block +8 (hook g_141CF8068 or sub_140771F10(p,0)) and null it, +0x10 = 0, sub_140775EE0(&+0x18),
xchg +0x30 with 0, sub_140775A90(&+0x18), free block +8 again; returns this.
Logic equal. The original keeps 0 in rsi (xor esi,esi up front) for every zero store and the xchg; ours uses immediates.
Tried: a pNull local, p10 = pBlock, size-typed field feeding the xchg.
