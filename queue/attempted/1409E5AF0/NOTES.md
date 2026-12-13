
## 2r-whbo (claude), 2026-12-13 07:32:53

Name lookup in a null-terminated { name, value } table at 0x14165F620: returns the value of the entry whose name equals szName (inline strcmp), nullptr if szName is null or no entry matches. The first parameter is unused.
Logic and layout match; the residue is register allocation (3 bytes): the original keeps the entry pointer in rax (its lea hoisted above the null test) and the strcmp cursor in rcx with r8d/edx for the bytes, ours uses r9 for the entry and rax for the cursor. Tried for, while, index and cached-name loops and both strcmp operand orders.
