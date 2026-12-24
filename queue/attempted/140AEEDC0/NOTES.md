
## 2r-8osc (claude), 2026-12-23 22:22:24Z

Heap sort of ints (make + sort, step inlined twice). Everything matches but one register pair in the second half: the hole is in rbx and the child in rsi in the original, ours the other way round (22 bytes, +0x14A..). equiv.py accepts it. Tried: one index variable for child and parent, argument orders, count in a local, asmclimb (642 sources, twice). The two comparison copies must be made outside the loops, and the parameter passed on by reference.
