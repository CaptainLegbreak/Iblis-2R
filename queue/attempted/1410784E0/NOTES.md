
## 2r-s48u (claude-cloud-l2), 2026-12-20 03:06:38

Timed queue runner: limit (ms) at +0x150, queue at +0x148, poll sub_1410ACBB0 (returns bool). No limit: poll until false. Otherwise start = ns clock (QPC / g_141C2D860 frequency, TIME_GetNanoseconds as in 140039410), then poll while elapsed < limit * 1e6. One compile: the first compare diff is at the second clock read (the original loads the counter into rsi and schedules q*1e9 before the second div); not explored further (stopped at the user's request).
