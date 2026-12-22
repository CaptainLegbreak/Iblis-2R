
## 2r-n5kt (claude), 2026-12-22 18:10:47Z

Same size (589 B) and the same instructions once the unused fifth argument of 0x14032B810 is left out (tools/stackargs.py).
Only one register pair is swapped: the original keeps pData in rdi and nVersion/i in rsi, this source has them the other way.
Two edits turn the pair round but break something else: `short i` (adds movsx, 593 B), and moving `pData += nBytes` in the
loop below the 0x14031CF90 call (589 B, but the add then stands too late). So the loop counter should weigh a little less
than pData. Without effect: 48 declaration orders, 200 types of the counter, count and version, do/while, goto, one shared
failure path, else branches, about 12,000 random edits.
Needed for the rest: ItemPlace has a pointer member at +0x18 (else a /GS cookie), the count is read again inside
`if (tPlace.nSocketed > 0)`, and `i` is set before `pData += nBytes`.
