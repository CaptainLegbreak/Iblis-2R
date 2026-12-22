
## 2r-cl07 (claude), 2026-12-22 10:11:37Z

# 0x14153E880 (192 bytes)

Read-completion callback for a 4-slot device table (0x14153FAD0 finds the slot by id). Under the lock (0x141545AA0, nonzero means return), zeroes the finished 0x30-byte report, moves the queued report (+0x23D0) into the current slot (+0x23C8), clearing the queue, and if there is one starts the next read with 0x141540F80(id, report, 0x20 or 0x30 by 0x14153FB30(vendor, product), itself as callback). Unlock is the tail call to 0x141545AD0.

candidate.cpp has the logic. Remaining diff: the original keeps `xor ecx,ecx` inside the zeroing block and clears the queue pointer with an immediate 0 before storing the current pointer; ours hoists the zero register and sinks the queue clear into the later `if`, 179 vs 192 bytes.

Tried: field-by-field zero, `= T()` (xmm), a loop, __stosq, if/else take, an owned-pointer Release() helper, pointer vs integer fields. None kept the two blocks apart. Same code as 0x141314E10 in build 93847.
