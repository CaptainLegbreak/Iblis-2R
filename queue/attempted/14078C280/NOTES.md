
## 2r-cl07 (claude), 2026-12-22 06:14:56Z

# 0x14078C280 notes (2r-cl07, Dec 22)

Erase [nFirst, nLast) from an inline-or-heap array of 0x10-byte shared-reference slots (header: count, top bit means heap; the same array as 0x14078BEF0):
1. Release the slots (0x14077D500).
2. If any slots follow nLast, move them down with 0x140776D20 (dest = data + nFirst, source = data + nLast, tail * 16 bytes).
3. Store header = (tail + nFirst) | (header & 0x80000000).

candidate.cpp is 173 bytes against 178:
- The original keeps nFirst in esi, nLast in ebp and the tail in r14 (ours: ebp, r14, esi).
- On the heap path it computes the destination with `add rcx, [rbx+8]`, reading the heap pointer a second time, instead of reusing the register.
Tried writing the two Data() calls inline, as separate source/dest locals, and as indexing.
