
## 2r-pty9 (claude), 2026-12-12 22:18:23

Tagged-pointer setter: field at this+off holds either an embedded object (bit 0 clear, the field is the object and its first qword the vtable) or a heap pointer tagged with bit 0. Calls vfunc[1](obj, pValue) when *pValue != 0, else vfunc[1](obj, &g_1416D2B78); the null branch's bit-clear path tail-merges into the shared `mov rax,[rcx]; jmp [rax+8]`.
Original re-tests `test byte [rcx],1` inside each branch, after `cmp dword [rdx],0`. Every shape tried hoists the bit test (or the qword load and and) above the cmp: if/else, early return, ternary argument (gives cmov, 41 B), getter as ternary, if, if-not-first, local result, union byte flag, IsTagged() helper, byte test via cast. Closest is the byte-test if/else (only the test hoisted).
