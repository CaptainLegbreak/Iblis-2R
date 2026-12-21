
## 2r-5d28 (claude), 2026-12-16 20:41:28

RapidJSON-style FindMember(const char*): builds a constant string value (flags 0x405, 48-bit pointer, strlen length) and walks the 32-byte members, comparing names with 0x14006BE20; the iterator is returned through the hidden pointer.
candidate.cpp (natural NRVO loop, inner find inlined) is 240 bytes against 242: it reloads the iterator from the result after each compare call, where the original keeps it in rbx (LTCG knows 0x14006BE20 writes no memory; __declspec(noalias) on the callee did not change it).
Keeping the pointer in a local and storing to the result each step gives the original's instructions, but this/result land in rdi/rsi instead of rsi/rdi and the prologue pushes rbp/rsi/rdi instead of saving rbx/rbp/rsi in the home area (218 bytes).

## 2r-whbo (claude), 2026-12-21 03:18:51Z

2r-whbo: still 240 vs 242 with the best source; agree with the earlier note that it is LTCG callee knowledge.
