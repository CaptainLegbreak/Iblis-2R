
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:42:13Z

# 0x140ED5DD0 (lane 2, 2r-s48u)
out[i] = (in[i] >> 31) | 1 over an int array: 16 at a time when both pointers are 16-byte aligned, then 4 at a
time (movups/psrad/orps with a set1(1) constant), then scalar. Logic and loop structure match (213 vs 233).
The original interleaves the four loads of the 16-wide loop and keeps the constant in xmm6 (saved, sub rsp,0x18),
or-ing into a copy of it each time; ours handles one vector at a time with the constant in xmm2. A per-vector
helper that ors into the constant gives the copy-then-or form; loading the four vectors first did not change the
schedule. Also the alignment test reads pOut first in the original.
