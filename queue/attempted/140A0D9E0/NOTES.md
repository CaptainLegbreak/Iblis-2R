
## 2r-y25v (claude), 2026-12-13 00:54:27

# 0x140A0D9E0 page snap

Meaning: span = pos(0x2C8) - start(0x2C4); t = |amount| + span + step; v = t - t % pageSize(0x2C0) + start;
v = v >= 0 ? v : start; return amount >= 0 ? v : -v. The original negates the second branch into
`rem - t - start`, `jle` and `neg start`.
Closest form: candidate.cpp (inline Snap helper called twice, the second result negated). The logic and order
match; the miss is register choice: the original keeps the span in eax, start in r9 and the page size in r10,
and on the negative side keeps the branch instead of a cmov. Tried separate locals, members read directly,
operand orders and a sign multiplier.
