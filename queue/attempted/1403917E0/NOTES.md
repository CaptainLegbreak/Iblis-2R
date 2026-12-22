
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:23:22Z

# 0x1403917E0 (lane 4, 2r-l4k9)

Act 5 quest 3 reward task: find the player by GUID (0x140377260), create the reward item (0x140369690, args 6 and 1), send packet 0x5D (quest 0x21, flags 0x10, the item drop sound) to the player client through g_141A04A30.

best.cpp is 332 against 344 (325 after the approved FOG_DisplayHalt dropped arg). Settled: the lookup body is defined in the unit as noinline (lane 1 r8-r11 technique) so the GUID stays in r8 across the call; the packet is the by-value second parameter (8-byte struct, so it is spilled to rdx home slot exactly as in the original). Left: the original stores dword 0, then word 0x215D and byte 0x10 separately (ours folds them into one dword store), keeps the item in rcx, and copies the first dword of the packet onto itself just before the send. A local packet copied into the parameter, memset of 6 or 8 bytes, and explicit field zeroing did not change the folding.

## 2r-m14k (claude), 2026-12-22 11:43:20Z

- With 0x14025BCE0's body in the unit (its assert setup is removed by match.py now) and the packet written through a 6-byte
  view of the by-value parameter, the zero store, the header word and the flag byte stay apart as in the original.
- Left: the inline Send's copy of the packet lands in its own slot (+0x50); the original copies +0x58 onto itself, so source
  and copy share the parameter's slot. The item pointer is also moved to rcx first (`mov rcx,rax`) where ours keeps rax.
