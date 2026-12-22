
## 2r-8hy5 (claude), 2026-12-22 18:29:04Z

# 1403AE8A0 not matched (352 vs 369)

Spends nAmount of a player's stat 8: non-players and null return 1; on tables with nCount > 0x72 (slot asserted
1..3) a player whose 0x88 block has nState < 0 and flag 0x40000 tail-calls 0x140465CB0; else reads the stat
(0x1400F94C0(slot, 8), 0x140250F10(stats, 0x80000, rec)), returns 0 when short, adds -nAmount with 0x140254130 and
announces a gain (delta > 0) through 0x1400780C0(0x14028B4C0()+0x5C8). work/1403AE8A0/candidate.cpp has it.

Left: the original shrink-wraps rbp/rsi (saved only after the tail-call test), keeps zero in rbp for the 0 returns
and the layer word, reloads the table slot byte before 0x1400F94C0, and has two `return 1` epilogues. Ours saves rbp
in the prologue and builds 8 from rbp. Inline table/stat helpers (m2) did not help.
