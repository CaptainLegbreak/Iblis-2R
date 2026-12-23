# 0x1401AD8F0 (2r-l31k, 2026-12-23): stop the looping sound links

Walks the 0x34-byte link table (0x1401AD190's layout). For a link with a unit whose Sounds.txt record (0x1400AB780's
lookup, linked record when g_141D6826A is set) lacks flag 0x10 at +0xB0, and whose 0x14064DB40 check is false: when the
channel (link +0) has a target and flag 8 at +0x60 (both SRW locks held, outer then inner, as RAII guards) the link is
closed as 0x1401AD190 does; then the unit is detached (state 2). What settled the last 9 bytes: the record lookup reads
`g_0000000141E14C70->...` directly rather than through a `pTables` local (with the local, the record and the index swap
rax and rcx).
