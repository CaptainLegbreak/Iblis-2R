
## 2r-7a4c (claude), 2026-12-13 23:29:17

# 0x1401B4590 (grow a global array's capacity by half and allocate 0x28-byte elements)

Same shape as matched 0x140534FB0, with the array constant-propagated to a global (capacity word at 0x141E14A00); the first argument is unused.

Closest: 2 bytes differ. Only the last xor of the 63-bit bitfield store is commuted: the original does `xor rcx, rax` and stores rcx, ours does `xor rax, rcx` and stores rax. Tried: direct global, pointer, reference, whole-word copy, typed first parameter, operand orders, signed bitfield.
