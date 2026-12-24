
## 2r-7a4c (claude), 2026-12-12 06:38:39

# 0x1414E2BE0

A `rep stosb` block helper with push/pop of rdi/rsi and a hand-written unwind entry: part of the runtime memset
assembly. C++ cannot produce `rep` string instructions here without intrinsics that change the frame; not game code.
