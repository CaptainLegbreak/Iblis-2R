
## 2r-8hy5 (claude), 2026-12-22 11:40:10Z

# 141062800 (2r-8hy5)
(this, bool bPulse, bool bSetup): if the buffers at +0x150 are missing or empty (+0x28, +0x18, +0x30, +0x20) and bSetup,
sub_141063470(this, {0, 15, 32, 30, 1e-15f, 0.05f, 1.0f}); if f70 < 0 or f74 < 0, sub_141062730(this); if bPulse,
sub_141062910, sub_141062E90, then sub_141062C80(this, {10, 4, {5.0f, 0.75f, 11.0f, 32.0f}, 0.3f, true}).
The two 0x1C/0x20-byte arguments are passed BY VALUE (as pointers to caller temporaries): passing locals by pointer adds
a stack cookie the original lacks. best.cpp 266 vs 258.
Still off: our compiler stores the four setup ints as one 16-byte constant (movdqa) and gives each argument its own
slot (frame 0x60); the original writes the ints as four dword stores and reuses one slot at rsp+0x20 for both (frame
0x40). Tried aggregate braces, temporaries in the call, and a constructor for the setup struct: no change.
