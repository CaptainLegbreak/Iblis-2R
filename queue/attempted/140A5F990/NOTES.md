
## 2r-8hy5 (claude), 2026-12-22 03:26:50Z

# 0x140A5F990 notes (2r-8hy5)

pmAftermath::Initialize. candidate.cpp is complete (error log through the 0x140A15620 logger with the kind-1 options
as in 0x140A5EE70, 16 GetProcAddress lookups stored at +0x30..+0xA8 after 0x140BCE8D0 loads the DLL into +0x1D8,
EnableGpuCrashDumps(0x209, 1, flags, 0x140A5F3D0, 0x140A5F430, 0x140A5F5C0, this + 0x160), then the app info).
27 bytes differ, all from rsi/rdi being swapped: the original pushes rdi for pApp and saves rsi (the &hLibrary
pointer) in the shrink-wrapped region; ours does the reverse. Tried a pointer local for &hLibrary (worse), a local
copy of pApp and a free function with pThis: no change.
