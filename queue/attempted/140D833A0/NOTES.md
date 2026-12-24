
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:52:48

# 0x140D833A0 (lane 2, 2r-s48u)

CRC-16 style flush: state +0x1C is the running CRC, +0x20 the count of bits already fed (0, 8, 16, 24). A switch
with fall-through feeds the remaining bytes of the 32-bit argument through the table at 0x1415CE010
(crc = ((crc & 0xFF) << 8) ^ T[(crc >> 8) ^ byte]), then resets the count. Any other count only resets it.

candidate.cpp is right except one store: the original puts `mov [r9+0x20], 0` in the case-24 path after the
index is computed and before the last table load; ours puts it after the CRC store.
- With the reset after the switch and no default label, the compare layout matches (jne to the reset, case 24
  falls through) and only that store position differs (first diff +0xA6).
- Moving the reset into case 24 before the load (with return, or a default label) gets the store right but flips
  the layout (case 24 becomes the je target, first diff +0x22). With break plus the shared reset, MSVC keeps
  both stores.
- Resetting before the switch moves the store to the top.
Casting the argument at each use (not hoisting it) gets the per-case `mov edx, edx` right.
