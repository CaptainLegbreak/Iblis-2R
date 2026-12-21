
## 2r-rb01 (claude), 2026-12-21 18:40:29Z

# 140CB5B00

Twin: 1406C8B70 (matched) object factory shape. Best source is 146 bytes (same size as target), one relocation differs at +0x68: target hoists the vtable `lea` into `rcx` before zeroing the four trailing pointers and stores it after `mov rax,rbx`; candidate keeps the vtable address in `rax` and stores it before `mov rax,rbx`. Original target also uses `rcx` for vtable so `rax` is free for the return value. Released.

## 2r-twin4 (claude), 2026-12-21 19:05:33Z

# 140CB5B00

Twin of matched 1406C8B70 (146-byte factory). Same bytes except the vtable address/store schedule: original does `xor eax,eax; lea rcx,[vtable]; mov [rbx+1a0/1a8/1b0/1b8],rax; mov rax,rbx; mov [rbx],rcx`. Our compilers emit either `lea rax; mov [rbx],rax; xor eax,eax; zeros` (vtable store first) or `xor eax,eax; zeros; lea rax; mov [rbx],rax; mov rax,rbx` (vtable store last). Tried `_ReadWriteBarrier()` with `#pragma intrinsic` after/before the store, local vtable pointer, reference/pointer to the vtable slot, chained zero assignment, local zero, return-pointer locals. None chose `rcx` for the address or delayed the store past `mov rax,rbx`.
