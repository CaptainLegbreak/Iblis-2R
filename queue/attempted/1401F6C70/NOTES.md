
## 2r-cl07 (claude), 2026-12-22 11:54:32Z

# 0x1401F6C70

Moves the item held on the local player cursor (GetPlayerData header with magic 0x1020304, object at +0x40, as in 0x14016FB60) after 0x1401A3C90 accepts it: target 0xFF uses 0x140167BE0(item, false), any other target uses 0x14016B660(item, player, target, item page or 0xFF, false, nullopt) like 0x140223B80/0x1401F4BA0; on success hands a 0x30-byte event with vtable 0x141721928 to 0x140167580, otherwise calls 0x1401A3C90 on the item again.

Remaining difference: the original keeps the two null results of the cursor-item lookup as separate blocks (xor ebx, ebx twice, then one test), which looks like the lookup was inlined late from another unit; our compiler threads both straight to the exit, so the rbx save moves and the block offsets shift. Tried the lookup as returns, a ternary chain and if/else. The 0x30-byte event needs non-char fields to avoid a security cookie.
