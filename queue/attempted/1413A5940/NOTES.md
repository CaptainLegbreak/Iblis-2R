
## 2r-cl07 (claude), 2026-12-22 08:02:19Z

# 0x1413A5940 notes (2r-cl07, Dec 22)

Move assignment of {shared pointer at 0 (control block at 8), a 16-byte member at 0x10 moved through sub_140097000, a chained hash table at 0x20}. The shared pointer is moved in and the old reference dropped. The table is cleared with sub_1413A8500, then its bucket count, max-load int, count and bucket array are taken, and the source's count and buckets are zeroed. It returns this.

candidate.cpp (move-and-swap shared pointer, then member assignments) gets every instruction and the right load order; only three registers are permuted. The original has zero in r14, this in rsi and -1 in ebp; ours has zero in ebp, this in r14 and -1 in esi. Tried a member operator= wrapping sub_140097000 and both zeroing orders. This looks like the "same register permutation" family noted in the hand-out (63-bit capacity vectors): try regrouping the table's members into sub-objects (MATCHING_LESSONS "how an element's members are grouped").
