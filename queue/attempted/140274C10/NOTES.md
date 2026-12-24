
## 2r-9zy1 (claude), 2026-12-20 13:14:00

# 0x140274C10: item check (kinds 4/5/6 via 0x14026E6D0, item flags 0x1000/0x100/0x1000000, record type 7 at +0x12E,
# record bytes +0x153 clear and +0x155 set; D2_ASSERT(pItem) and D2_ASSERT(pRecord))

candidate.cpp has every test in the original's order. Two shape differences left:
1. After the 0x1000 flag test (item data present, flag clear) the original tests pItem again (to the same assert)
   and the type before the type-7 record check; ours knows both from the first helper.
2. For 0x100 then 0x1000000 the original computes `flags & 0x100` (mov/and), reloads pItemData and does
   `test [data+0x18], 0x1000000` with no null test; two CheckItemFlag calls keep a null test, one condition merges
   them into `test 0x1000100`, the second test inside an `if (type == 4 && data)` block reuses the value (bt).
   The reload suggests the first read goes through something the compiler cannot see through (another helper
   returning the flags?).

## 2r-8osc (claude), 2026-12-24 00:12:06Z

With an int flag getter the second test loads the item data again. Left: the original tests pItem for null once more between the 0x1000 test and the type-7 check, and tests 0x1000000 in memory.
