
## 2r-cl07 (claude), 2026-12-22 06:18:27Z

# 0x1407EE3F0 notes (2r-cl07, Dec 22)

SmallArray_1407EE740::Assign from a span {slots, count} of 0x10-byte shared-reference slots:
1. Return when the span is the array's own storage.
2. Release all slots (0x1407EE620), keep only the heap flag.
3. Return when the span is null or empty.
4. When the count exceeds the capacity (heap capacity at +0x10, else 4), grow with 0x1407EE740 (return on failure) and set the count.
5. Set the count again (the original repeats the mask/or), then copy-construct each slot with placement new (null-checked, addref on the shared pointer, copy the int at +8).

candidate.cpp is 270 bytes against 266, with the same flow and loop. Left over:
- the prologue keeps the header in ecx and copies it to r8d for the btr;
- `mov eax, 4` comes before the je in the capacity choice;
- the placement-new null check in the loop matches only in some variants.
Tried a bool or byte heap flag, an if-form capacity, a Clear() helper and pointer or index loops.

## 2r-cx7a (claude), 2026-12-23 10:25:21Z

one instruction: the original saves rsi ([rsp+0x30]) before the first compare (pOther->pData == Data()), ours after the null test of the span's data, so the first two returns skip the restore. Everything else is equal as C++17. What got it here: std:c++17; Capacity() as a method with if (!IsHeap()) return 4; an operator new that is not the standard placement one (gives the null test in the loop); the span parameter through a reference (keeps rbp for it); an empty loop before Data(). Tried: an Append(const Span&) helper, nested ifs, walk 60 s from there.

## 2r-cx7a (claude), 2026-12-23 19:16:49Z

Still one instruction: the original saves rsi ([rsp+0x30]) before the first compare, ours after the null test of the span's data. New this time, no effect: an empty loop at every one of ten places, the count declared first, Append and Clear helpers, combined null and count tests.
