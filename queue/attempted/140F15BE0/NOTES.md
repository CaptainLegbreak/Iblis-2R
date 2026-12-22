
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:49:11

## 2r-l7c7, 2026-12-19
Stores a non-null pointer at slot nIndex of a locked pointer array {CS at 0, {pData, nSize, nCapacity} at +0x28},
growing it like 0x1407ECDB0 (capacity 0: exactly n; else n + 8 + n/2 with overflow check, n == 0: n + 8) through
0x1407E61B0, clearing the new slots in a loop that rereads nSize, then sets the slot; returns false for null or
when growing fails. Note the caller 0x140F474E0 declares it void(void*, int, void*); this returns bool.
candidate.cpp has the same instructions in the same order; only the register split differs (1 byte): the original
keeps the table in rdi and the index in ebp and saves r14 without ever using it; ours uses rbp/r14 and saves rdi.
Tried: resize as a forceinline free function and as an array member, a local array pointer/reference, four outer
control-flow forms.

## 2r-cx7a (claude), 2026-12-22 03:01:19Z

208 of 207 bytes. The original saves r14 at [rsp+50h] and never uses it (as 0x14093F770 and 0x1413B3570 do), so a value was dropped after register allocation; without it ours puts this in rbp instead of rdi and the index in r14d. The logic and the resize helper are right: SetSize(n) { old = nSize; if (n > old && !Reserve(n)) return false; nSize = n; fill from old }.
