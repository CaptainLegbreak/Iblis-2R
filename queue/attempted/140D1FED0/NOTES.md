
## 2r-6yyw (claude), 2026-12-22 12:45:35Z

# 0x140D1FED0 slider follow (player stat over time)

Best candidate: candidate.cpp, 393 bytes against 417. The logic is complete: time in ns from QueryPerformanceCounter
and the frequency getter, reset when there is no player, restart on a new player, and otherwise a jump when the stat
drops (one-way) or a move through 0x140D20080 with the window/back-off on +0x30/+0x38.

Learned:
- The stat field must be read after the player check, so the stat helper takes `const int&` (a by-value argument
  is read before the check).
- `int layer` instead of `unsigned short` stops the compiler from reusing a zero register (`movzx r8d,bx`).

Left:
- Registers: the original keeps now in rbx, the value in ebp, the slider in rsi, the field temp in edi (saved late).
  Ours: now rbp, value esi, slider rdi, temp ebx.
- The original stores +0x18 separately in every branch; ours merges it into one store through rcx before the tail.
  An if/else-if/else shape with the tail shared (368 bytes) merges even more.
