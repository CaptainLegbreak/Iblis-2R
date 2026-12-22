
## 2r-8hy5 (claude), 2026-12-22 07:48:19Z

# 14009A450 — anti-cheat worker singleton getter

Function-local static (thread-safe init) of a 0xA8-byte worker, returns its address. Ctor in member order:
0x00/0x08/0x10 pointers = 0, 0x18 bool = 0; queue at 0x20 (two 16-byte zero slots + SRWLOCK at 0x40);
condition variable at 0x48 (InitializeConditionVariable); second queue at 0x50 (+ SRWLOCK 0x70);
callback at 0x78 (tagged word = 1, storage zeroed; original stores 0x98 first); then
sub_140BD1C10("ACSDK", 4, "<>", 0, "NetEase Anticheat is disabled on global regions."); atexit(sub_1415ADDB0) by hand
(the matched 1415ADDB0 is its exit-time destructor).

Best: 285 vs 284 (scripts: 09a450.py; candidate in work/). Key finding: put the static in an inline helper
(external-linkage local static) — a plain local static lets MSVC drop the zero stores before the first call.
Remaining: the original zeroes each queue's two slots with two registers (xmm0/xmm1) re-made after each call;
ours CSEs one zero into xmm6 and saves/restores it (__m128i members), or uses one movups register with plain pointers.
