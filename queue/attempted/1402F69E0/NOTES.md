
## 2r-cl07 (claude), 2026-12-22 13:21:04Z

# 0x1402F69E0

Result: DIFF (396 vs 364). Maze room placement step: at the current depth (+0x1F0), pick the first side at random from the seed at +0 (1 or 2) when unset (-1 in the int array at +0x13C) and use it, else flip to the other side (array at +0x100) and return 0 once both were tried; then place the room's rect (16-byte rects from +0x8) against its parent's rect (parent index at node +0xC in the 0x18-byte nodes at +0xF8) by side: 1 left-aligned top, 0 below right-aligned, 2 left bottom-aligned, 3 above, 4 right; returns 1.
Index-based rect access and a case-1 test before the switch get the placement code close. Remaining difference: our build duplicates the placement code into both branches of the side choice (the original jumps to one copy) and addresses the first-side array through `lea r8, [idx+0x4F]`.
Tried: with/without a local for the first side, a 15-entry first-side array.
