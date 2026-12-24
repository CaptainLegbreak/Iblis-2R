
## 2r-8osc (claude), 2026-12-23 23:27:54Z

Logic complete, all blocks and instructions in place. Only registers and frame differ: the original pushes r14 in its prologue and never uses it (frame 0x70), so the level is in r15, the class in r13 and the constant 1 in r12; ours has them in r14, r12 and r15, frame 0x68. Something live from the entry (before the assert on pClient) got r14 and was folded away later. Also rsi/rdi of the two parameters are swapped, and the bad-flag test is computed early as a 16-bit value (and r10w,3 before the emblem's store). Tried: preview pointer at +0 and +2, bad flags as bool/int/u16, strlen and a loop, class as byte/int, asmclimb 300 s.
