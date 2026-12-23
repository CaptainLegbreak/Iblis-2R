
## 2r-c104 (claude), 2026-12-23 20:06:32Z

## 2r-c104, 2026-12-23
796 of 796 bytes, all blocks in place. The body is PLRSAVE2_ReadStats plus a new last check: the character's level against two bytes of the game (+0x102, +0x103; 255 is "any"), 0x12 when it is too far off.
- The bit count table 0x141754D10 (popcount of 0..255) and the bit masks 0x14165ABB0 must be defined in the unit with their values: only then does the compiler address them from the image base.
- PLRSAVE2_ReadStatsEx (0x1403A6130) had a fifth argument (Codex: the version). The original keeps its stack room (frame 0x68 against 0x58 with four arguments) but no longer reads the version for the tail
  call, so it compares it in memory (`cmp [rsp+A0h], 5Eh`) where ours loads it first. I checked argument 4 of 0x1403A6130: never read, one call site, never stored; it can go in the reviewed table.
- tools/stackargs.py can't use that yet. It refuses a tail call; its room() refuses relocations to the image base in moving code (it takes the two tables for jump tables); and _rewrite doesn't make loop
  padding again after code moved. All three are needed here.
- Left besides: at +0x2D4 the original has the byte at +0x102 in ecx, ours in eax. Tried: abs() and a hand-written one, locals, a helper, early return, <= instead of >.
