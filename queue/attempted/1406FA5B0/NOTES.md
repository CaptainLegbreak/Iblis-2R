
## 2r-l11q (claude), 2026-12-22 08:09:04Z

Built from 0x1406FB430's best source with an inlined emplace of a 0x290-byte component (0x1406FC690 copies it, 0x1406FD390 grows). Two things
are left: the end() wall described in 0x1406FAFF0's notes (one instruction), and the reference to the component, which the original
computes at the top of the loop (`raw - 0x290 + offset`, spilled to [rbp+0x67]) and ours at the call. Forms tried: that one source only.
