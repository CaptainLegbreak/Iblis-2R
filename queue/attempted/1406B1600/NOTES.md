
## 2r-8osc (claude), 2026-12-23 19:54:23Z

Scrolls a list so an item shows (0 at the start, 1 at the end, 2 only when needed). One byte longer than the original; every step is there.
Left: (1) pThis in rdi and the offset in rbx, the original has them the other way round; making nMode a long long swaps them, so the
zero the two share decides it; (2) the original's `neg al; sbb r8d,r8d; add r8d,2` for `bBehind ? 1 : 2`, ours `movzx; inc` with the
opposite setcc; the original's flag is opaque to the compiler (a struct of two flags returned by a function gives the sbb, but packs both
into ax); (3) the two GetWorldSize results have slots of their own (+0x98 home, +0x20), ours reuse +0x80.
What worked: the callees 0x1401891A0, 0x140189160 and 0x1406AFFA0 defined in the unit (r10 and r11 live across them), points copied through
a helper by value, an empty loop after the item's size and one before the orientation test, the fit flag read once.
