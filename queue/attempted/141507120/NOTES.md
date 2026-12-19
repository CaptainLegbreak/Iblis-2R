
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:20:41

# 0x141507120
Lehmer generator: state g_141F71B48; when zero, seeded with (signed) TIME_GetNanoseconds() % 4294967291 (same helper as matched 1400394C0:
QueryPerformanceCounter + g_141D1CA38 frequency); next = state * 279470273 % 4294967291 (unsigned), stored and returned as unsigned int.
Same length, 18 bytes differ: register choice only. The original keeps the frequency in rcx and computes the whole-seconds product
before the second div; ours keeps it in r8. Tried the matched helper forms (locals, single expression, signed return).
