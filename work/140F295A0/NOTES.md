# 140F295A0

Run 2 table 0x1417AE5A0 (Game/unknown), slot 32. Nearby matched slots: slot34 140F2ABD0 Iface140F2ABD0 wrapper calling virtual slot10 with 7 args, slot31 140F2ABD0-like? and slot31? Read BRIEF and neighbours. Guess: entry 32 in the run2 interface/callback table, likely an interface dispatch wrapper near Iface140F2ABD0.

Facts before code: matched neighbours 140F2ABD0 and 140F2ABC0 are 16-byte interface dispatch wrappers (Iface->Virtual10/Virtual12); 140F2AE60 is a 110-byte element-copy dispatcher. Target 140F295A0 is a 2210-byte SIMD routine with a 171-byte prologue, xmm8/xmm9 saves, float clamp/minps/cvttps2dq to int arrays and coordinate writes; it is clearly a different kind of method from both neighbours. One attempt only per stop rule.

Attempt 1 (starter empty body): DIFF, 3/2210 bytes, 2/528 instructions. Guessed name: run2 callback-table entry 32, a SIMD float-clamp/coordinate conversion routine, not an interface wrapper. Blocker: neighbours 140F2ABD0/140F2ABC0 are tiny virtual dispatch wrappers; target is a 2210-byte SIMD routine, so stopped after attempt 1.
