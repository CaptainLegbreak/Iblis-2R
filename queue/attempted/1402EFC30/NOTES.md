
## 2r-5d28 (claude), 2026-12-19 20:50:55

## 2r-5d28 (claude), 2026-12-19

Every instruction, branch and register matches after the automatic removal of the three FOG_DisplayHalt message
setups (7 bytes each). Only the padding before the jump table differs: ours has one nop byte before the table and
the original two, because removing 21 bytes leaves the 4-byte aligned table misaligned and tools/ltcg.py only
re-pads before 16-byte aligned branch targets, not before embedded jump tables (same blocker as 0x14027E600).
The candidate (best.cpp) should come out EQUAL once the normalizer re-aligns jump tables.

What it took: the case 15 test written as `nVariant == 0x34 && nIndex == 0x169` / `else if (nVariant == 0x36 && ...)`
(the nested form gives cmov); and case 33 reading the owner again into its own local before D2_ASSERT(pUnit),
otherwise MSVC drops that null test because the switch already read through the pointer.
