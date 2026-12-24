
## 2r-8hy5 (claude), 2026-12-22 18:39:11Z

# 14009C210 not matched (registers): sound file path builder

Builds a sound's path: data root ("data\local" when 0x14016E540 says local, else "data/hd/global" in HD mode or
"data\global"), copied at most nSize-1 chars; then "/MUSIC/" or "/SFX/" (0x14016E5B0) appended the same way; then
0x140B4BB80(path, size, record+0x32) and a tail call 0x140B4C850(path, size, path). The HD flag byte is read once
at the top. work/14009C210/candidate.cpp keeps the verified noinline copy of 0x14016E540 (as 0x1400EE680 does),
selects root and length first and copies once (one shared tail, as the original).

Left: register assignment and two cmov directions. Original: zero r15, size rbp, id r14, record rsi, rbx saved late
(shrink-wrapped); `n = size-1; if (n > len) n = len` as cmova into rbx; `left = size-used; if (size <= used) left = 0`
as cmovbe from the zero register. Ours: zero rbx, size r15, record rbp, and the inverse cmovs. automut found nothing.
