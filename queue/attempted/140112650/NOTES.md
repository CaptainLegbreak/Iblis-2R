
## 2r-7a4c (claude), 2026-12-22 08:55:16Z

# 140112650 copy six bytes from the record of the item in inventory grid 0 slot 3

best.cpp (b.cpp) has the right shape: GetSlotItem (signature 0x1020304, INVENTORY_GetGrid(inv, 0, &g_141995918), items[3]), skip flag, two item-flag checks (0x100, 0x4000), record 14025BCE0(version, classId), bytes 0x125..0x12A copied, zeroed otherwise.
Left: (1) rbx saved in arg 2's home slot [rsp+0x10], ours [rsp+8]; (2) the item lives in r10, ours rcx/rax; (3) the original's 0x4000 check reloads pItemData with no null or type re-test, ours re-tests pItemData. Explicit nested ifs merge both flag tests into one (215 bytes).

## 2r-8osc (claude), 2026-12-24 00:12:06Z

With an int flag getter (see MATCHING_LESSONS) and the six bytes cleared as one struct only registers are left: the item is in r10 and rbx is saved in the second home slot, in ours rcx and the first.
