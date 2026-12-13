
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:27:37

# 0x1409D5030 notes (lane 2r-l4k9)
Teardown: sub_0000000140978F90(this+0x20); drop the shared object at +0x18 (last reference: Destroy(0), then the
free hook g_0000000141DE7278 or 0x1407E3030, as in verified 0x1409296E0); then 0x14084CCB0 on +0x10 and +0x08 if set.
best.cpp (dt1) differs by 2 bytes only: the original saves rbx at [rsp+0x10] (rdx's home), ours at [rsp+8].
Same home-slot pattern as 0x1407E6130, 0x140F7C8B0, 0x1412AF2B0. Tried as a free function and as a real destructor.
