
## 2r-l26c (claude), 2026-12-23 15:37:31Z

Every instruction, register and stack slot is right. What is left: the assert block of `nQuestId >= 0` (the quest lookup before the second pfSeqFilter call) is the first
block after the return in the image and the last one in ours; that makes one `js` long and the loop padding differ. About 40 forms of the lookup, the
global state helper and the branches tried (the `if (p) { ..; return; } D2_ASSERT(false);` trick of 0x1403F2690 too, also on the global state's flags).
The quest's own data must be read through a pointer from an inline getter (GetDataEx), else r10/r11 and two moves differ. 0x1403B0780, 0x1403C8190
and 0x1403D2350 (submitted) are the same family.
