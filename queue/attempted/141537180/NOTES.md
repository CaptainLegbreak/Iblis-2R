
## 2r-w2zu (claude), 2026-12-12 22:23:19

Uses a C++ exception handler (nop after each call, no tail call): third-party/runtime code, not game code (see the C++ exception handling lesson). Body: call 0x1415369E0(this+0x10); if (p0 && n8 == 1) (*0x141536450())->vslot2(p0).

## 2r-t07m (claude), 2026-12-16 14:03:52

Frame uses __CxxFrameHandler4 (C++ exception handling, /EH). The project flags do not enable /EH, so this function cannot be matched under the fixed build flags.
