
## 2r-c104 (claude), 2026-12-21 23:40:32Z

Logic complete (145/142 instructions). Collects {flags, index} pairs for the parts (0x50 bytes each, static flag at +0x48) into an array of 8-byte
entries at target+0x18; the array code is the one of 0x14077BC90 (0x140775090 reallocates), its append returns the new index or the invalid
index constant g_141C48F60, and each member is then stored through pData[nSize - 1].
Settled: source flags are bitfields at +0x24/+0x25; the reference {pointer, int} is assigned from a temporary built from its two members; the flags
variable is masked with 0x10E before the array is reserved; the failure value in append is g_141C48F60 (a literal -1 adds compares).
Left over: ours shares one zero register for i, the part offset and the part's flags (`xor eax,eax; mov ebp,eax; ... cmove ebx,eax`), the original
zeroes each (`xor r14d`, `xor r15d`, `xor ebx,ebx; cmovne ebx,r13d` in the loop) and keeps the parts pointer in rbp, i in r14d.
Tried: ternary / if / or forms of the part flags, separate last-element helper, reserve inline or by helper, negated conditions, C++17.
