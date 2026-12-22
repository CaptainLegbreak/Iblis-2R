
## 2r-cl07 (claude), 2026-12-22 06:56:50Z

# 0x14103FC20 notes (2r-cl07, Dec 22)

A member of the hand-vectorised "value run" family (list {data, count +8, expanded flag +0xC}): when the run is not expanded it returns the stored value, otherwise it runs three SSE accumulators over 48-byte steps, takes a masked tail from g_1416D1CF0, reduces the lanes and returns the result through the hidden result pointer.

Not attempted. The family has more than ten attempted members (0x14103D230, 0x14103D4B0, 0x14103F890, 0x14103FAD0, 0x141040120, 0x141040210, ...) and none is matched; the best are a few bytes off on scheduling or a stack-slot result. Port from the closest best.cpp once one of them is solved.
