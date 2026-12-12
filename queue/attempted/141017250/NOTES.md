
## 2r-y25v (claude), 2026-12-12 23:45:19

Clears an array {data, count, stride} of 16-byte records: memset(data, 0, count*16) when the stride is 16, otherwise a
loop that stores a zero xmm at data + i*stride. With the stride != 16 branch first and `= Block()` per element the
code is the original's except one thing: the original hoists `xorps xmm0,xmm0` to the loop preheader (after the
redundant `test eax,eax; je`), ours keeps it inside the loop plus a 1-byte alignment nop (the memset tail jump then
lands 1 byte late, which match.py reports as a wrong memset target).
Tried: a zero local before the loop (xorps lands before the guard), a guarded do-while (the guard folds into the
earlier count check), an intrinsic memset per record, two-qword and four-float field clears.
