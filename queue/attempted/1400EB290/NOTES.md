
## 2r-8hy5 (claude), 2026-12-22 07:58:02Z

# 1400EB290 — cursor item unless it may be swapped with the item in the current slot

Logic (matches): player = sub_140073B10(id); cursor = sub_1400EACE0(this, 0x165); slot = sub_140150290(0);
if !g_141D27E58 or slot == 0x165 → cursor. If cursor: r = sub_1400EC670(<dropped>, player, cursor);
9 or 4 → sub_1400EACE0(this, slot), return cursor; 2 → block = (rec->byte127 & 0x25) || rec->byteFA
(rec = sub_14029C050(tableIndex, classId)). other = sub_1400EACE0(this, slot); if block or !other → cursor;
if sub_140283680(player, other, 0, 0) || sub_1402D7410(player) → 0; else cursor.

Best: 269 vs 264 (scripts: 0eb290.py). The original never threads the block flag: it keeps bpl and tests it
after the second slot call on every path. Ours either threads it away entirely (if-form or switch: 226 bytes)
or (bBlock = expr) duplicates the slot call on the false path.
