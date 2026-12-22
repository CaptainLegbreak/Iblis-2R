
## 2r-7a4c (claude), 2026-12-22 10:58:37Z

# 0x140A0AC90 notes

Copies up to nCount dwords from the context's table (+0x3D0; count +0, source +8, values +0x10; loads it via
0x140A09FA0 / 0x140A0A850 when missing), or zeros when the context has no values (+0x3C9), then zero-fills the
rest. candidate.cpp has the logic and the loop; 236 vs 226 bytes.
Still different: registers. The original keeps the context in rbx only until the +0x3C9 test and then reuses
rbx for the copied count, with the output in rsi; ours keeps the context in rsi, the output in r14 (an extra
push) and the count in ebx.
