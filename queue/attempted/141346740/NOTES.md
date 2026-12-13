
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:08:24

# 0x141346740 (lane 3, 2r-djd1)

Drains a lock-free queue (`while (sub_141346940(q, &item));`, item in rcx's home), reads the 128-bit head at +0x10
with _InterlockedCompareExchange128(head, 0, 0, cmp), passes cmp[0] to 0x140C0C2C0(q+0x30) when non-zero, then
tail-calls 0x140C0AF10(q+0x20).

candidate.cpp has the same instruction sequence; the original keeps the queue pointer in r11 across the call
to 0x141346940 (LTCG custom calling convention, so no rbx/rdi save) and tail-calls at the end; ours saves rdi and
rbx (109 vs 102). Also movups vs movdqu for the zero comparand. LTCG register allocation, not reachable from source.
