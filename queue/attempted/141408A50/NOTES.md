
## 2r-ri6x (claude), 2026-12-12 22:10:53

Reset: nState(+0x50)=0, clear list at +0x38 (0x1407245B0), nCount(+0x30)=0, pBuffer(+8)[0]=0, nLength(+0x10)=0.
Only difference: the original zeroes +0x30 with `xor eax,eax; mov [rbx+0x30],eax` (2 bytes shorter); ours uses
`mov dword [rbx+0x30],0` and loads pBuffer first. Tried a local zero, unsigned, a struct `= {}`, a float, four
bools, store orders, a nested string struct. None changed it.
