
## 2r-cl07 (claude), 2026-12-21 05:02:48Z

# 0x140D03C80 (time left until a Unix time, as days/hours/minutes/seconds)

v1.cpp: 9 bytes differ, all in one instruction pair. The clock read follows 0x14005C210
(FILETIME through the pointer at 0x141D1CA40, high word copied first, *100 + epoch offset in ns,
/1e9). Left: the original subtracts the days as `imul rcx,rax,0x15180; sub rbx,rcx`; ours folds it
into `imul rcx,rax,-0x15180; add rbx,rcx` (the hours step keeps the sub in both). Tried: casts,
86400ll * nDays, a named product, splitting nTarget - now, a signed remainder (v2 to v8).
