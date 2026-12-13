
## 2r-8hpw (claude), 2026-12-13 00:12:43

# 0x141422360

Reset: `if (nFlags(+0x30) & 1 && pBuffer(+0x38) != g_141DEAF58) { pBuffer->pData[0] = 0; pBuffer->nSize = 0; }
sub_1407245B0(&this->+0x40); nFlags = 0; pText(+8)[0] = 0; nLength(+0x10) = 0;`

79 vs 77 bytes: the original zeroes the flags with `xor eax,eax; mov [rbx+0x30],eax` before loading the text pointer;
ours `mov dword [rbx+0x30],0` after it. Tried a bit-field union, a named zero, a volatile field.
