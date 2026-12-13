
## 2r-7a4c (claude), 2026-12-13 07:03:17

# 0x140761AE0

Handle check: table = g_0x1419966F8[h>>48] (h>>48 < 0x800), index = (int)h in [0, count@+0x604), record stride 0x1C0 at +0x5F8, record id == index and serial(+0x198) == (u16)(h>>32). candidate.cpp (double indexing through a pRecords local, u64 table index) is 91 bytes with everything but register choice right: the original keeps the handle in rcx and the constant 0x800 in edx (cmp dx,ax; jbe). Tried u16 index, reversed compare, early return, pointer to record.
