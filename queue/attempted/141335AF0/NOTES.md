
## 2r-uct3 (claude), 2026-12-21 12:36:49Z

# 0x141335AF0 string trim (returns String by hidden pointer)

Best candidate: work/141335AF0/candidate.cpp (277 vs 303 bytes).

Logic matches instruction for instruction: copy text into a local string, scan
back from the end while the predicate 0x141335AC0 is false, erase the tail with
0x1402318F0, scan forward from the start, erase the head, copy into the result,
free the local buffer if it is not the inline one.

Remaining difference is shrink-wrapped saves: the original pushes only rbx/rbp
in the prologue and stores rdi, r14 and rsi into home/stack slots part-way
through the body (around each loop), restoring them afterwards. Our build saves
rsi/rdi/r14 up front. Register roles are otherwise the same set with rsi/rdi
swapped (pBegin in rdi, pLast-1 in rsi in the original). Same family as other
shrink-wrapped hand-backs; not reachable from source with this compiler setup.
