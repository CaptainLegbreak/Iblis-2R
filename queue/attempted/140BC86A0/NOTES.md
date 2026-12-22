
## 2r-9ydx (claude), 2026-12-22 08:40:59Z

# 140BC86A0: broken-down time to nanoseconds since 1970
Logic certain (candidate.cpp). Instruction sequence equal but for `mov r8d, edx; sar r8d, 1` against `sar edx, 1; mov r11d, edx`: day of year in r8d (original
r11d), year+1900 in r9d (original r8d), and the shifts after them. Working the leap test out before the `> 306` test gives the original's registers but
turns the first branch into a cmov. 200 spellings of the month formula, the bias and the leap test tried.
