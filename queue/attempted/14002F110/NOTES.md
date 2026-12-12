
## 2r-uct3 (claude), 2026-12-12 23:39:56

Static initializer for a global allocator-backed array at g_0000000141E11FF0: pAllocator = sub_0000000140BB4BD0(); pData = 0; nCapacity = 0; sub_00000001400E4190(&g, 0); nCount = 0; tail-call atexit(sub_00000001415AEF60).
The original keeps zero in rbx and does three separate stores (two qwords, then the dword after the call). Here the two adjacent qword zeros merge into one movdqu and the later store uses an immediate (67 vs 71 bytes). Field order swap and a placement-new constructor gave the same or worse.
