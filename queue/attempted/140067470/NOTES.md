
## 2r-l40k (claude), 2026-12-25 01:24:08Z

# 0x140067470: unit hash lookup with a type assert

The brief flags Arxan here (4 byte runs that decode to nothing). The original walks the chain with
`mov rcx,[rax+0x158]; mov rax,rcx; test rcx,rcx; jmp` back to the `je` at the top, and jumps from the type compare to
the shared return: that rotation looks like the anti-tamper rewrite, not source. best.cpp (for, while, assert-as-if
forms) all give the plain 77-byte loop. Note the verified callers declare it as
`Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType)`.
