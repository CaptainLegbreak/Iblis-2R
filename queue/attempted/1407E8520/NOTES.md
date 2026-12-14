
## 2r-8hy5 (claude), 2026-12-14 16:59:02

# 0x1407E8520
Reset: free block +8 (hook g_141DE7278 or sub_1407E3030(p,0)) and null it, +0x10 = 0, sub_1407E7000(&+0x18),
xchg +0x30 with 0, sub_1407E6BB0(&+0x18), free block +8 again; returns this.
Logic equal. The original keeps 0 in rsi (xor esi,esi up front) for every zero store and the xchg; ours uses immediates.
Tried: a pNull local, p10 = pBlock, size-typed field feeding the xchg.
