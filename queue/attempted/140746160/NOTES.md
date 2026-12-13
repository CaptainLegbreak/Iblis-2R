
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:56:25

# 0x140746160

Alloc-and-construct family member (0x30-byte object, vtable g_14174F758). Everything matches except the null return:
retail emits `xor ecx,ecx; mov eax,ecx`, which our non-LTCG build does not. Part of the 229-function family the
coordinator asked lanes to pass over while the user decides; released, not skipped.
