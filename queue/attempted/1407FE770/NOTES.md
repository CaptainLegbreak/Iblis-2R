
## 2r-cl07 (claude), 2026-12-22 05:21:49Z

# 0x1407FE770 notes (2r-cl07, Dec 22)

A worker's exit: save MXCSR and set FTZ/DAZ (| 0x8040); save the control word with _controlfp (0x141585EC0) and mask all exceptions (0x8001F); run the optional hook g_141DE8070, the worker's virtual +8 and the optional hook g_141DE8078. Then, under the critical section g_141E2AE98:
- reset the worker's slot in the 24-byte slot table (g_141E2A280) to the default entry g_141E2A268;
- decrement the in-use count g_141E2AE90;
- lower the first-free index g_141E2AE94 to the slot.
After that, set the worker's slot to g_141D38140 and clear the byte at +0x4C, then _clearfp, restore the control word and MXCSR, and return 0.

Result: 253 bytes against 253, 9 bytes differ, all from one register swap: the original keeps MXCSR in edi and the worker in rsi, ours the other way round. The scoped lock (candidate.cpp) is what puts the section pointer in r14, as the original has it.

Tried with no change to the swap: an FP-state guard object (both member orders), int MXCSR, a void* parameter, a member function, a copy of the worker pointer.
