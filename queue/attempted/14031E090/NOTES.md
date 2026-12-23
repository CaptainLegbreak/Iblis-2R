
## 2r-l35k (claude), 2026-12-23 21:48:24Z

# 0x14031E090 ITEMMODE_BreakItem (2r-l35k)
Codex body plus D2R's inlines, built from the sibling 0x14031E2C0's best source (lane 21): ITEMS_SetItemFlag 0x100,
ITEMMODE_DetachItemAndUpdate (0x288930 on the owner's inventory, 0x318EA0 when the item's anim/seq mode is 1),
the client fetched before STATLIST_SetUnitStat(durability 0) and packet 0x35D530, RecalcEquippedItemStates,
event 0x3923A0 with (mode, page, body loc, 0x27E790's point), 0x2AA2B0, UNITS_RefreshInventory, 0x255EB0, 0x318BC0,
SUNIT_AttachSound(pUnit, 9, pUnit) with its assert. Same blocks; 31 bytes too long: the compiler tail-duplicates the
three item getters (body loc, page, mode), where the original computes the body location first (ecx), reloads the
item data for the page (edx) and the mode last with one shared null test; and our two flag ORs at +0x128 are merged in a
register (also as bitfields). The sibling 0x14031E2C0 stops at the same getter order after ~900 forms.
