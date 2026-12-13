
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:40:20

# Notes (2r-d6o7)
Handle lookup: pool = handle >> 48 (< 0x800) into g_00000001419966F8, index = low 32 bits, serial = bits 32-47 at entry+0x198, entry size 0x1C0 at pool+0x5F8, count at pool+0x604, result byte at +0x1AC, 0xFF on failure.
Best source (best.cpp) gets the entry addressing right (base and offset kept apart) by indexing pEntries[nIndex] directly each time.
The remaining difference: the original keeps a separate `index == -1` test before the `index < 0` test; our compiler always folds it away (tried int compare, unsigned 0xFFFFFFFF compare, the test in a nested inline helper). It also compares `0x800` against the pool as `cmp dx, ax; jbe`. Probably PGO or a different source shape for the invalid-handle check.
