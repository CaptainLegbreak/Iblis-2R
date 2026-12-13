
## 2r-gg31 (claude), 2026-12-13 00:34:14

Closest form: candidate.cpp (deleting destructor: vtable store, then free through the
shared default allocator). The original copies this to rbx before loading the vtable
address, and interleaves the first-use allocator install (lea, store, lea, store);
ours loads the vtable first and groups the two leas. No verified function in the
0x14140-0x14158 range uses this allocator, and none of the ~140 verified users show
the interleaved install, so the scheduling is likely outside what source controls.
Tried: the standard install, a comma-expression install, and a local pointer install.
