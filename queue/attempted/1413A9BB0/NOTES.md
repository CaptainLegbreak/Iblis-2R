
## 2r-cx7a (claude), 2026-12-23 23:23:01Z

1131 of 1137 bytes. Solved on the way: the frame's release written out twice (pObject then pCounts, and the other way round) instead of a reset() member, which made the compiler keep three member addresses in registers; tOnClose takes no argument; two calls with true and false for the final flag; return first when the frame isn't whole. One empty loop after the mask loop moves the message pointer to rcx, as in the original. Left: rsi and ebx swapped in both releases, rdx and r8 for the close callback (ours rcx and dl), and test qword [rdi], -2 where ours loads and masks
