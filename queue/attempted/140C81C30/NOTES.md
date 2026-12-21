# 0x140C81C30 locked shutdown of a registry-held service (state 4 -> 3)

Not attempted in source. The original saves rsi after the null test and rdi after
the cmpxchg (shrink-wrapped), and rsi is saved without ever being used, which
points to LTCG register state from an inlined caller. Shape for whoever tries:
registry(0x140C062C0)+0x508590 -> service; AcquireSRWLockExclusive(+0x508270);
if cmpxchg(+0x508198, 4 -> -1) succeeds: a tagged pointer at +0x5082A8 (bit 0 =
heap) gets virtual slot 1 called with +0x508290, 0x1400B0B60 on +0x508278,
+0x508298 = 0, then slot 0 (delete, flag 0) and 0x14005F1C0 on the holder; state
set to 3 with xchg; ReleaseSRWLockExclusive.
