
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

Best source: 24 instructions differ.
- `return ... : nullptr` in SUNIT_GetClient, NOT `Keep(nullptr)`: 86 -> 24.
- Left: nHand and the scratch place (nFreeLoc, the point's temporary) have each other's slots ([rbp-5D] and [rbp-69]); the block for a null pPlayer in the clear-cursor packet sits at the end in the image, in line in ours.
- `if (Hold(!pUnit))` (an int of its own with an empty loop) in SendClearCursor moves that block to the end (seen in a search), but the slots stay swapped.
- Tried for the slots: scopes, order of declaration, a separate variable for 0x1402877E0's result, comparing whole places.
