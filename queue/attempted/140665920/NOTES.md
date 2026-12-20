
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:53:06

# 0x140665920 (find entry by name in a chain of tables)

candidate.cpp is 2 bytes off: the hoisted first character of szName lives in ebp in the original and in esi in ours (both save rbp and rsi). Everything else is exact.

Settled: the outer loop is a do-while (no null test of the first table); the name compare is an inlined loop `c1=*a++; c2=*b++; while (c1 && c1 == c2) {...} return c1 == c2;` (unsigned-char loads into int); entries are 0x30 bytes with the name pointer first; the result is &pEntries[i] with i an int.

Tried without effect on the register: unsigned c1/c2 (longer), loading c2 first, separate ++ statements, an early `return false` on mismatch, taking the entry pointer first, hoisting count/entries into locals, an unsigned char* name parameter.
