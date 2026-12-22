
## 2r-8hy5 (claude), 2026-12-22 05:41:11Z

# 1413AE8A0 (2r-8hy5)

Getter: locks the weak source (+0x18 object, +0x20 rep; lock loop re-reads the use count each pass), and if
the source is in state 2 fills the result (kind 2, name via 14005CDA0 from +0x58/+0x60, +0x80 int, +0x84 short);
otherwise (or when expired) asks the fallback (+0x8, slot 4) to fill the result.

candidate.cpp is 11 bytes off: home-slot offsets, and the lock loop's temporary is edx in ours (ecx in the
original), so ours keeps `this` in rcx and the result in rsi, the original keeps the result in rdx and reads
this through rbp. Tried: for(;;) and do-while loops, an Incref helper, return by value.
