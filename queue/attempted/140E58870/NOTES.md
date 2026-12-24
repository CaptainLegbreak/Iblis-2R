
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:03:19

# 0x140E58870
List copy assignment (16-byte entries, size 0x08, capacity 0x0C, grow 1407A5400, then copies the int at 0x14).
best: pDest local read before the compare, reloaded after a grow; entry copy-ctor zeroes then copies +8, +0.
Still 5 bytes long: the original counts the loop up (edx from 0, inc, cmp edi, jb) and keeps the source in rsi, count in edi;
ours counts down (sub rdx,1) and swaps rsi/rdi. Pointer-increment and helper-function loop forms did not help.
