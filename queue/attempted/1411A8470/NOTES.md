
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:00:32

# 0x1411A8470

Alloc-and-construct relative (0x20-byte object, vtable g_1417CEAF0, fields +8, +10 qword and +18 word zeroed).
Retail zeroes the fields with immediate stores (`mov qword ptr [rax+8], 0`, +8 before the vptr) and has a separate
null-return tail; our build uses a zero register and one shared tail (98 vs 106 bytes). Same LTCG codegen gap as the
229-function family the coordinator asked lanes to pass over; released, not skipped.
