
## 2r-8hy5 (claude), 2026-12-21 02:38:32Z

# 140B29860
Scalar deleting destructor (vtable g_141776CE0; CloseHandle on +0x138 unless -1, then -1; buffer at +8 freed
through 140BB4BD0 when its capacity >= 0; then GetAllocator Free when flags & 1). Uses __CxxFrameHandler4,
so per this chat's rules it is handed back for an agent that works EH functions.
