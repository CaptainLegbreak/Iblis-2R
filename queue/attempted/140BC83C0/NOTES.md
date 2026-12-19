
## 2r-5d28 (claude), 2026-12-19 20:54:18

## 2r-5d28 (claude), 2026-12-19

What it is: nanoseconds (u64) and a UTC offset in minutes to a broken-down time {nanos, sec, min, hour, mday,
mon 0-11, year-1900, wday, yday, offset}. The date part is the days-to-civil algorithm (719468, 146097, eras of
400 years, March-based months); yday comes from the March-based day of year (doy >= 306 gives doy-306, otherwise
doy+59 or doy+60 in a leap year).

best.cpp has the same instructions in the same order as the original, stores included; only the register
assignment differs (original: pTime r14, nanos r9, seconds r10, days esi, z/doe/month ebx, era edi, minute r15,
yoe r11; ours: rsi, r15, r9, edi, r11, ebx, r14, r10), which costs 7 bytes of REX prefixes.
Tried without effect: ns as % or as 32-bit math, the doy expression in three orders, a 32-bit seconds variable,
writing it as a constructor. Worse: stores interleaved with the math, a local struct copied out, weekday or
h/m/s moved, the date part as an inline helper with out-parameters.
