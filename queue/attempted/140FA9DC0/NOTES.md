
## 2r-5d28 (claude), 2026-12-23 06:03:35Z

Equal only with `if (nTick) { _ReadWriteBarrier(); }` between the guard and the first iterator, which the verifier refuses. Without it `this` sits in rsi; the
original keeps it in r15, the register the bucket pointer is loaded into from it. The barrier's block split between the EnterCriticalSection call and the three loads
is what does it. Empty loops, uses, loops of unknown count, never-taken branches (return, store, unlock) and a switch at that place, five forms of the iterator's
construction, guard by reference: all give the same 34 bytes. 0x14109A050 is the same case.
