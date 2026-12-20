
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:24:40

# 0x1409B7080 notes (lane 7, 2r-l7c7)

Pair array SetCount: grows through 0x1407EFEA0 (capacity 0 -> exactly n, else n + 8 + n/2 with overflow check),
constructs the new 0x18-byte pairs in place (null-tested placement, two 0x0C halves each built by 0x1403264A0),
then stores the count. Shrinking only stores the count.

Best source (candidate.cpp) is 15 bytes off, all in the construct loop:
- the original loads pData into rdx between `sub ebx, ebp` and `jns`; ours loads it after the jns into rax;
- the inner two-half loop uses rdi as pointer and rbx as counter in the original, swapped in ours.
Key finds: the goto form of the grow logic gets the branch layout exact; `for (int i = nDiff; i; ++i, ++pPair)`
gets nCount into rbp like the original. Tried: pointer computed before the test, loop-only guard, pointer-walk
inner loop, inline construct-range helper (misaligns), unsigned counters.
