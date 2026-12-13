
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:43:38

# 0x1403E47F0 (lane 3, chat 2r-djd1)

D2_ASSERT(pObject); info = holder(+0x100)->ppInfo(+0x18) deref or null; unless pOverride (+0x40) is set or the info's
level (+0x208) is 0 or 1, sets value = low byte of +0x4C + (nHigh << 8) into both +0x4C and +0x50.

Best: 3 bytes differ (after the matcher removes the assert's dropped string argument). Everything matches except the
add's register: the original computes `add eax, edx` and stores eax; ours computes `add edx, eax` and stores edx.
Tried: both operand orders, & 0xFF, unsigned, *256, a named low-byte local, storing through the field (reload, 114).
