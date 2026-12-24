
## 2r-cx7a (claude), 2026-12-22 13:10:51Z

One register pair and four bytes: the result flag is sil and the stat list rbp in the original, ours has them exchanged (bpl needs a REX prefix, so 396 vs 400 bytes). Everything else agrees. Note the logic: fade 1 to 15 answers at once, above 15 the inventory is searched for an ethereal item. The extra block's address is taken without testing the item data (add rcx,0xa0; je). Tried: asmclimb (6,000 rewrites), flag as int/byte/reference, unread parameters, C++17.

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x1405651B0 (2r-8osc, 2026-12-23)

two callee-saved registers exchanged: result flag sil and stat list rbp in the original, bpl and rsi here.

Loop solved: ITEMS_CheckItemFlag with the null test inside, then the extra block without a data test (gives cmp edx,edx). 10 differences left from 38, all from that exchange. 640 rewrites tried.
