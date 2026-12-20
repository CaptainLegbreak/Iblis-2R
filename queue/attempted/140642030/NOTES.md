
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 01:52:35

# 0x140642030

Runs two checks (0x140761BE0 on the handle at +0, 0x140641F50), refreshes (0x140642570), then looks up the handle: table = g_1419966F8[handle>>48] (< 0x800), index = low 32 bits (-1 and negatives rejected, must be below the count at +0x604), entry = +0x5F8 + index*0x1C0 whose index must match. If the generation at +0x198 equals bits 32-47 and the table's +0x4CC is 0, it calls 0x140761250(entry, table, 0). It always ends with a tail call to 0x140642860. best.cpp has the logic (182 bytes against 205).

What's left: the original runs the lookup twice without merging the loads. It reloads the table pointer from the global and the entries pointer after the validity test, and keeps a separate `cmp eax,-1` before the sign test. That looks like two inlined helpers that weren't merged at link time. Our one-file compile merges the loads and folds the -1 test. I didn't try volatile tricks, since they wouldn't be honest source.
