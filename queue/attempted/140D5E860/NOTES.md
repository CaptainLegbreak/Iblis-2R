
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 16:37:09

# 0x140D5E860 (lane 2r-l4k9)
Two-position form of the 0x140D5E3A0 family: IsActive(), then 0x140D7F250(pScene, -, 0, 0, &from, &to) == 0, with
from = (xmm1..xmm3) and to = the three stack floats. best.cpp: bytes equal except scheduling. With the LTCG entry for
0x140D7F250 arg 1 the matcher strips our xor edx,edx, but the compiler scheduled the rest around it: 9 bytes differ
at +0x56 (lea rax,[rsp+0x40] placed after the first movss instead of before). Same 'zero register stays' limit as
14101E9F0. The Vec3 needs a user constructor to avoid a /GS cookie (lesson line 136).
