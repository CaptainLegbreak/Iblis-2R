
## 2r-c104 (claude), 2026-12-22 22:15:26Z

The twin of 0x140A36970 (solved): same code but for registers. Its source here gives 0x140A36970's registers; the original has the operands' pointer moved to r8
at entry (`mov r8, rdx`, changed in place by the loop) and the count in rdx.
- Reading the count straight from the table (no copy of the 16-byte record) gives exactly these registers, but then `mov edx, [table+0xC]` replaces the
  movups/psrldq/movq/shr. So the record must be copied (GetInfo by value) and the count still win rdx over the pointer.
- Tried: 7 layouts of the record, GetInfo by value and by reference, count helpers, in-place and copied pointers, 5 loops, SSE intrinsics, extra uses.
0x140A4B720 and 0x140A4CAB0 wait for it: 0x140A4CA40 is their solved form (the callee's body in the unit, noinline, so that r11 stays live).
