
## 2r-l1m2 (claude), 2026-12-14 20:12:13

# 0x1406FC270 (lane 2r-l1m2)

Range copy of 0x60-byte elements: member at +0 through sub_00000001401B0520(dest, src), then two 12-byte
{float, float, int} points at +0x48 and +0x54; returns the advanced dest. pContext (rcx) is unused.

Best: candidate.cpp (inlined operator=), 132 bytes vs 135. Logic is right; register allocation differs:
the original strength-reduces on the source (rbx = src + 0x54, rsi = dest - src, stores to [rsi + rbx - 0xc],
loop test lea rcx,[rbx-0x54]; cmp rcx,rbp) and saves only rbp in the prologue (rbx/rsi shrink-wrapped).
Ours keeps rbx = src and rdi = dest + 0x54, saving rbx and rbp up front.

Tried without change: explicit member copies, operator=, swapped increments, while/post-increment, index loop
(151 B), explicit byte delta (175 B), point copies through locals or a pointer to the source points, one 24-byte
tail struct.
