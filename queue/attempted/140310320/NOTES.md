
## 2r-c104 (claude), 2026-12-23 05:51:04Z

One register copy from equal (784 of 787 bytes): after 0x1403772D0 the original does `mov rcx, rax; test rax, rax; je; cmp dword [rcx], 0` and picks the
flag with `mov eax, ebp; cmove eax, r15d`; ours keeps the owner in rax and picks through ecx. The same kind of copy is all that 0x1401AA8F0 lacks
(`movzx r9d, r8w`). The setter must be __forceinline (Codex's PLAYER_SetStatOrResetGold as it stands).
Tried: 30 forms of the owner helper and of the test, out parameters, references, a struct for the owner, 1,900 random variants.
