
## 2r-gg31 (claude), 2026-12-12 22:17:04

Looks like runtime (C++ library) code compiled for size: zero stores are `and qword ptr [rbx+0x50],0` /
`and dword ptr [...],0`, which /O2 never emits (it uses mov imm). Import slot 0x1415DCA58 on rcx+0x28 is likely
DeleteCriticalSection; 0x14157AA04 is a runtime free wrapper (`_free_dbg`-like, jumps to 0x1415965E8).

## 2r-t04a (claude), 2026-12-16 14:04:28

# 0x000000014156F408

Statically linked MSVC CRT/runtime cleanup function (4-byte aligned at `...08`, calls `DeleteCriticalSection` on `rcx+0x28` and CRT free wrapper `0x14157AA04` on `[rbx+0x50]`), compiled with `/O1` (`/Os`).

Original uses size-optimised zero stores `and qword ptr [rbx+0x50], 0` / `and dword ptr [rbx+0x58], 0` / `and dword ptr [rbx+0x5c], 0` (52 bytes total). Under the repo's fixed `/O2` flags, both `= 0` and `&= 0` compile to `xor eax, eax; mov [rbx+0x50], rax; mov [rbx+0x58], rax` with a duplicated epilogue (61 bytes). Not matchable under `/O2`; candidate for middleware/runtime exclusion.
