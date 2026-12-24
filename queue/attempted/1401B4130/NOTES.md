
## 2r-cl07 (claude), 2026-12-22 11:54:32Z

# 0x1401B4130

Moves the item held on the local player cursor (GetPlayerData header with magic 0x1020304, object at +0x40, as in 0x140141620) after 0x140166540 accepts it: target 0xFF uses 0x1401396C0(item, false), any other target uses 0x14013D2A0(item, player, target, item page or 0xFF, false, nullopt) like 0x1401DFF50/0x1401B23C0; on success hands a 0x30-byte event with vtable 0x1416356D8 to 0x1401390A0, otherwise calls 0x140166540 on the item again.

Remaining difference: the original keeps the two null results of the cursor-item lookup as separate blocks (xor ebx, ebx twice, then one test), which looks like the lookup was inlined late from another unit; our compiler threads both straight to the exit, so the rbx save moves and the block offsets shift. Tried the lookup as returns, a ternary chain and if/else. The 0x30-byte event needs non-char fields to avoid a security cookie.
