
## 2r-7a4c (claude), 2026-12-12 06:38:47

# 0x1414E2E80

A `rep movsb` block helper with push/pop of rdi/rsi and a hand-written unwind entry: part of the runtime memcpy
assembly. C++ cannot produce `rep` string instructions here without intrinsics that change the frame; not game code.
