
## 2r-l41k (claude), 2026-12-25 05:49:57Z

# 0x140355A30 and 0x140355640 notes (2r-l41k)
Twins: the player's stats section of a save (mark 0x6667, then stat id 9 bits, layer, value; end mark 0x1FF). 0x140355640 clamps each value to its save bits, 0x140355A30 writes 32 bits.
Debug pair DCA3B0. BITMANIP_Write (0x14075C470) is inlined for the 9-bit and 32-bit writes and called for the others; the size is nBytePos plus one when nBitPos isn't 0.
The logic of candidate.cpp is complete. Left: the original keeps no frame pointer (rbp holds the capacity) and saves registers late in the frame; ours takes rbp as frame pointer,
and every register after that differs. contrib/permute/fastwalk.py gave nothing in 45 s.

## 2r-l41k (claude), 2026-12-30 12:00:22Z

From 205 to 24 of 258 instructions off (2026-12-30), all registers. What did it: noalias on 0x14075C470 and 0x1400DD5D0, the writer passed to
0x14075C470 as a plain pointer (the one-pointer struct makes every byte store reload the writer), the stats in a char buffer, `nBitPos = 0`
between the two increments, and the size as `if (!nBitPos) return nBytePos; return nBytePos + 1;`.
Left: the count of copied stats is in r9 (original r8) and is widened before its test; the first inlined write has nBits in r8 and nCount in rdx
(original the other way round); the last inlined write reads the bit position from a second copy (original `mov rcx, rsi` before its loop).
Without effect: bodies of both callees in the unit, all loop forms, helpers for the minimum, empty destructors and loops, a walk of 90 s.
The twin 0x140355640 should gain the same way.
