# 140F2A420

Run 2 table 0x1417AE5A0 (Game/unknown), slot 35. Bracketed by matched slot34 140F2ABD0 (Iface wrapper, 7 args) and matched slot36 140F2ABC0 (Iface wrapper, 5 args). Guess: entry 35 between two interface wrappers in the run2 callback table.

Facts: run 2 table 0x1417AE5A0 slot 35 is bracketed by matched 140F2ABD0 (16-byte Iface140F2ABD0 virtual dispatch wrapper, 7 args) and 140F2ABC0 (16-byte Iface140F2ABC0 virtual dispatch wrapper, 5 args). Target 140F2A420 is a 1689-byte SIMD float/coordinate routine with a 162-byte prologue and xmm6/xmm7/xmm8 saves, 528 instructions. It is clearly a different kind of method from both neighbours, so stopped after attempt 1.
