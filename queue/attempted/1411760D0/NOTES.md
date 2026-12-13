
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:01:03

# 0x1411760D0

Alloc-and-construct family member (0x28-byte object, vtable g_1417CBF80). Everything matches except the null return:
retail emits `xor ecx,ecx; mov eax,ecx`, which our non-LTCG build does not. Part of the 229-function family the
coordinator asked lanes to pass over while the user decides; released, not skipped.
