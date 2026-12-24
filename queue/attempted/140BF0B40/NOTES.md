
## 2r-7a4c (claude), 2026-12-12 06:14:51

# 0x140BF0B40

Callback tail calls where the original loads the target into a register first (`mov rax,[rcx+8] ... jmp rax`, or `mov r10,[vtbl+N]; jmp r10`, or copies the object to r10 instead of rax). Plain C gives `mov rax,rcx ... jmp [rax+8]` (or `jmp [rax+N]` for the virtual call). Tried: function-pointer typedef with a local; return types int, __int64, void*, char, bool; a template functor operator(); copying the struct to a local; a plain virtual call; an explicit vtable struct with a named local (the MATCHING_LESSONS 0x141B08DE0 recipe gives the memory jump here). Same family: 0x141185AB0, 0x140BB71E0, 0x140BD80A0, 0x140BF0B40, 0x140BFE050. Sibling callbacks in this range (0x140B96180, 0x140BDBAB0, 0x140BB4FA0) match the plain form, so the difference is probably in the callback type or the caller context, not the flags.
