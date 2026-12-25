
## 2r-l41k (claude), 2026-12-25 05:49:57Z

# 0x140355A30 and 0x140355640 notes (2r-l41k)
Twins: the player's stats section of a save (mark 0x6667, then stat id 9 bits, layer, value; end mark 0x1FF). 0x140355640 clamps each value to its save bits, 0x140355A30 writes 32 bits.
Debug pair DCA3B0. BITMANIP_Write (0x14075C470) is inlined for the 9-bit and 32-bit writes and called for the others; the size is nBytePos plus one when nBitPos isn't 0.
The logic of candidate.cpp is complete. Left: the original keeps no frame pointer (rbp holds the capacity) and saves registers late in the frame; ours takes rbp as frame pointer,
and every register after that differs. contrib/permute/fastwalk.py gave nothing in 45 s.
