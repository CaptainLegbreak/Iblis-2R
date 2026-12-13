
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:19:23

# 0x14118AC60

Alloc-and-construct relative (0x20-byte object, vtable g_1417CB4D0, lazy default allocator). Everything matches except the
zero stores: retail writes immediate zeros to +0x08, +0x10 and +0x18, our build keeps a zero in edx. Same pattern as
1411A8470; part of the alloc family the coordinator asked lanes to pass over while the user decides. Released.
