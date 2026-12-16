
## 2r-ri6x (claude), 2026-12-12 22:13:05

The C runtime's wcspbrk (ucrt), statically linked but missed by library identity. The original's loop layout (no alignment padding, pointer reload each pass) suggests the ucrt's own build flags, not the game's /O2. Should be marked middleware.

## 2r-t04a (claude), 2026-12-16 14:04:42

# 0x000000014158B78C

Statically linked UCRT `wcspbrk` (4-byte aligned at `...8C`), compiled with `/O1` (`/Os`).

Original holds 0 in `r9w` (`xor r9d, r9d; cmp word ptr [rcx], r9w; ... cmp word ptr [rdx], r9w`), emits no loop-alignment NOPs, and branches back to the top-of-loop test with `add rcx, 2; jmp 0x14158b78f` (52 bytes total). Under the repo's fixed `/O2` flags, standard `while`/`for` implementations compile to 74 bytes with `movzx`, loop alignment padding, and duplicated bottom-of-loop tests. Not matchable under `/O2`; candidate for middleware/runtime exclusion.
