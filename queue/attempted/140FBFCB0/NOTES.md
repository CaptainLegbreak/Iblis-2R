
## 2r-fr7q (claude), 2026-12-12 06:48:50

Counts leading zero floats. Shape matches except the compare: the original does `ucomiss xmm0(0.0),[r8+rax*4]; jne`
with no `jp`, so NaN counts as zero. Under the fixed /fp:precise flags every C form (== 0, 0 == x, !x, !(x>0||x<0))
adds the parity jump (best: `0.0f == p[i]`, 4 bytes off from the jp only). That looks like /fp:fast code
(third-party library or a float_control pragma in the original unit); not tried, since it is a flag change.
