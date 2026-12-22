
## 2r-7a4c (claude), 2026-12-22 11:53:12Z

# 0x1400DF620 notes

Sets a unit's mode when its class supports it: reads type / class / current mode (stored mode for a
player or monster with an animation, else +0x0C; 6 / -1 / 0 for no unit) into the parameter slots, lets
0x140293F90 adjust them, maps mode 14 to the current mode, checks the class record's mode bit
(0x14006CB50(version, class) +0xF0, g_dwBitMasks), and calls 0x1400DF4E0(unit, mode); mode 12 first
asserts the owner at +0x78, clears its +0x30 and calls 0x1400E22F0 (tail call).

candidate.cpp matches except two things (15 bytes):
- the original's frame is 16 bytes larger (sub rsp,0x30 vs 0x20) with nothing visible stored in the extra
  space (same pattern as 0x14033EE50); I think it is left by a helper inlined at link time;
- the mode-bit check is `and eax, [mask]` in the original, `test byte [mask], al` in ours.
Adding an unused local would fix the frame but is not source, so I stopped here.
