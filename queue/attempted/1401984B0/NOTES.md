
## 2r-c104 (claude), 2026-12-22 03:03:47Z

What it is: a grid widget's cell position. Point f(this, out, int64 nIndex): offset (0x628, 0x62C) and cell size
(0x5B8+0x638, 0x5BC+0x63C) both times GetScale() (parent's 0x140154A50 or 1.0, times +0x80), size through floorf;
column = i % 4, row = i / 4, row count = (0x6A0 && 0x6A4 > 4 && !0x1401D87B0()) ? (n <= 1 ? 1 : n) : 1 with
n = (0x6A4 + 3) / 4; result = (col * w + x, (rows - row - 1) * h + y).

Settled: 0x140154A50 and 0x1401D87B0 must be `static __declspec(noinline)` bodies in the unit (r8/xmm values live
across them); the offset is a Point built from both products (y evaluated first); the size sums become floats before
the second GetScale(); the result goes through a temporary at [rsp+0x60] and is copied as 8 bytes, which a second
local (`Point tR = tPos; return tR;`) or an Add(Point a, const Point& b) { a.nX += ...; return a; } gives.

Left: register choice only (18-20 aligned differences). Original: index in rbx, this in rdi, out in rsi, x/y in
r14/r15, parent in r8, the row count built in ecx; ours index r14/rsi, this rbx, out rdi, count in eax. The original
also multiplies `xmm1 *= scale` in place where ours copies the scale to xmm0 first.
