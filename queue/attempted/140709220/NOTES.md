
## 2r-8hy5 (claude), 2026-12-22 03:30:47Z

# 0x140709220 notes (2r-8hy5)

Implicit spring damping over particles [nStart(+0xE2), nEnd(+0xDC)) with nonzero weight (+0x8): stiffness and
damping are min(x, rate(+0x334) * 0.25f) * 6.2831855f, scale = +0x330, bias = 2 * fBias; per particle
t = rate_i(+0x10) * vDamping + vStiffness, tt = t*t*vScale, r = rcp((t*vBias + tt)*vScale + 1),
pos(+0x108) += (((r*vel(+0x120)) - (pos - prev(+0x140))*(tt*r)) - vel) * vScale. The same loop is emitted twice,
for nMode(+0xF2) > 0 and <= 0. candidate.cpp has all of it (610 vs 602).
Left: the original reloads pos for the final add (`addps xmm1,[rcx+r10]`) and keeps the 0.0 compare value in
xmm5 and the ones vector hoisted in xmm10; ours CSEs the pos load into a register, which pushes the zero into a
callee-saved xmm and shifts the splat registers. Aligned `*(const __m128*)` reads for prev and the final pos got
closer (from 638 bytes).
