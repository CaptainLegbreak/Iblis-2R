
## 2r-c104 (claude), 2026-12-22 09:54:51Z

InsertGap for one element of six 8-byte members (0x30 bytes), model 0x14008AA90. best.cpp gives 230 of 230 instructions with one spot left:
the capacity merge starts from the old value (`mov rax, r8; xor rax, rdi`), the original from the new one.
Settled: the members' grouping (1,3,2), the backward loop on its own copy of the end pointer
(`const Entry* pFrom = pLast; while (pFrom != pFirst) { --pFrom; --pTo; const Entry& tFrom = *pFrom; *pTo = tFrom; }`).
The order flips with about 320 to 480 more numbered locals (tested with padding, not submitted): 48 growth spellings,
wrapper classes of 1 to 4 levels per member, by-reference and by-value copy helpers don't reach that.
