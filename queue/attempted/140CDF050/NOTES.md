
## 2r-7a4c (claude), 2026-12-21 05:05:02Z

# 0x140CDF050 near-miss (23 bytes): clock start

Object +0xC60 is a clock object (vtable slots 0x48 and 0x50 take a bool): if present, call both with true;
stamp clock+0x148 with TIME_GetNanoseconds (the inline of matched 1400394C0) once, setting +0x145; set
+0x144 and clear +0x90; stamp object+0xC68 with TIME_GetNanoseconds.

candidate.cpp: the original keeps the +0x145 store after the stamp (ours hoists it above the division; a
volatile store fixes that, marked non-original). What is left: the two inlined QueryPerformanceCounter
counters share home slot [rsp+0x30] in the original with rbx/rsi saved at +0x38/+0x40; ours puts the counter at
+0x38 and the saves at +0x40/+0x48, and reloads the clock into rsi instead of rax for the +0x144 store.
Probably late (LTCG) inlining of TIME_GetNanoseconds, as in 140BA0C00.
