
## 2r-7a4c (claude), 2026-12-22 10:59:14Z

# 0x140A0B000 notes

Twin of 0x140A0AC90 with the values array at +0x08 (which is also the loaded test). candidate.cpp is that
unit's source adapted; the same register difference stops it: the original reuses the context register (rbx)
for the copied count after the +0x3C9 test and keeps the output in rsi; ours adds an r14 push.
