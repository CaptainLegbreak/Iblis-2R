
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:05:33

# 0x000000014101EAB0

Shape: guard on the table (non-null, two non-null pointers, index < count), then call 0x0000000141027AB0 with
(this, table, a3, a4, a5, ?, ?, table->pIds[index]); on false or a failed guard, tail call 0x00000001410230B0(this).

Everything but the call setup matches. The original sets only stack arguments 5 ([rsp+0x20]) and 8 ([rsp+0x38]) and
keeps a 0x50 frame; 0x0000000141027AB0 reads only those two of its stack arguments ([rsp+0xc0] and [rsp+0xd8] after its
0x98-byte prologue). So LTCG dropped the setup of arguments 6 and 7 (0-based 5 and 6), and the 16 extra bytes of
frame look like a temporary that fed one of them (a 16-byte struct passed by value, copy dropped).
build/ltcg_dropped_args.json has no entry for 0x0000000141027AB0, so a unit compiled alone sets them and comes out 110 bytes.

Owner side: a manual entry for 0x0000000141027AB0 with dropped [5, 6] (only stack-argument setup) should let this match;
the frame size may still differ by 0x10 if the dropped argument was a by-value struct copy.
