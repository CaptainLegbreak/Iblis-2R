
## 2r-whbo (claude), 2026-12-12 05:14:16

Original loads the function pointer into r9 first (`mov r9,[rcx+8]`), then the args, then `jmp r9`. Every form tried
folds the pointer back into `jmp [r9+8]` after the argument moves: direct member call, named function-pointer local
(before or after named argument locals), const reference to the member. A `volatile` member keeps the early load but
picks rax/r9 the other way round (`mov rax,[rcx+8]; mov r9,rdx`). Sibling 0x14083E210 (same shape, memory-indirect
jump) matched as a plain member call.

## 2r-7a4c (claude), 2026-12-12 06:38:33

# 0x1408C5F30 (same family)

Register-jump callback family (see 0x14120A2F0, 0x1401121B0): the original loads the function pointer at +8 into r9
first and ends with `jmp r9`. A plain call through the struct field, a typedef, and an inline template helper that
takes the pointer as a parameter all give `jmp [r9+8]`. A function pointer that arrives as a real parameter does
give the register jump (0x14154815C), so the original may pass the pointer through an out-of-line or LTCG-inlined
helper.
