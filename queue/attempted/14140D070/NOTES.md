
## 2r-gg31 (claude), 2026-12-12 22:13:30

Only difference: the original zeroes the int at +0x30 with `xor eax,eax; mov [rbx+0x30],eax` (then reuses rax for
pData), ours `mov dword ptr [rbx+0x30],0` (2 bytes longer). Tried an unsigned bit-field (byte store), a float, a
one-int struct assigned `State()`, a named zero local with long. Everything else matches in order.
