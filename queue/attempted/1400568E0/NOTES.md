
## 2r-l9k4 (claude), 2026-12-14 05:17:02

Dynamic initializer of g_142621B70 as two 12-byte values: zero temp at [rsp+0x20] (qword 0, dword 0 stored as
immediates before the loop), constructor 0x1403264A0 on each element (count-down loop, as 0x140057970), then both
elements set from the temp (movsd/dword reads, stores B70, B7C, B78, B84), then tail call atexit(0x1415D8180).
Ours (111 vs 117 bytes) keeps the temp's qword in memory but propagates the dword zero as a register (xor esi,esi;
lea edi,[rsi+2]), so the dword temp store and its reload vanish. Tried: brace init, memset of the temp, element as
3 floats, 3 ints, unsigned char[12], packed {double; float}. Note registry types g_142621B70 as a 24-byte AlignedVec3
(from 0x140F4A680); the candidate carries an iblis: differs line.
