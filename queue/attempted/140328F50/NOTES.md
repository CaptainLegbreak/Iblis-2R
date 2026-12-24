
## 2r-7a4c (claude), 2026-12-22 18:42:21Z

# 0x140328F50 notes

Party-member walk callback (0x140329080 forwards here): context {ppItem, ppList, pMax, pCount}. Asserts count < max
and that the unit is a player, then, with the player's records (playerdata+0x220), checks whether the player already
has a record for the item: runeword (item flag 0x4000000 -> 0x1402734E0(item,0)->+0x46, kind 2), unique (quality 7,
kind 1) or set (quality 5, kind 0) by file index +0x34, via 0x1402DDC70(records, kind, id). If none, appends the
player's playerdata+0xF0 entry's +0x18 value to the list.

best.cpp: the shape is right once the item check has no outer type test (the original re-tests type 4 in the else
path because only ITEMS_CheckItemFlag/GetItemData check it) and ITEMS_CheckItemFlag returns flags & mask (and eax,
not test). Left: the records select is `ebp=0; lea; cmovne` in the original but `lea; cmove rbp,rsi` here in every
form tried (?:, if, != form, getter helpers); rsi is saved to +0x50 instead of +0x48; cl emits a 2-byte rex push for
the first push. Callees 0x1402734E0 and 0x1402DDC70 are still open.

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x140328F50 (2r-8osc, 2026-12-23)

records select: the original has ebp=0; lea; cmovne, ours lea; cmove, with rsi saved one slot lower.

No change from this attempt beyond the flag getter variants.
