
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:45:04

# 0x1411CD460

Alloc-and-construct family member (0x30-byte object, vtable g_1417D4430). Everything matches except the null return:
retail emits `xor ecx,ecx; mov eax,ecx`, which our non-LTCG build does not. Part of the 229-function family the
coordinator asked lanes to pass over while the user decides; released, not skipped.
