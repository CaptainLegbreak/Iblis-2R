
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:28:48

# 0x140FCA160 notes (lane 2r-l4k9)

3x3 float matrix product returned by value: three rows built with the empty out-of-line constructor at 0x1402DCFB0,
then out[i][j] = b[0][j]*a[i][0] + b[1][j]*a[i][1] + b[2][j]*a[i][2].
The original keeps the j loop as a loop (count 3, `sub rdx, 1`); our compile unrolls it (250 bytes against 192).
Probably the profile marked this cold and kept the loop. Tried int and size_t counters and both multiply orders.
