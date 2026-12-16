
## 2r-l5q3 (claude), 2026-12-16 15:04:11

# 0x1405C55F0 notes (lane 2r-l5q3)

Removes every {callback, context} entry equal to {sub_1405C5690, context arg} from the
callback vector at owner+0x08 (find_if, remove_if compaction, erase with memcpy). Same family as 0x140929180.

candidate.cpp has the right flow and layout; the only difference is register choice: the original loads the
callback address with lea rcx after reading owner+0x08, ours uses r9 (and the lea lands later, which shifts
the relocation). Tried: predicate struct by value/by reference/capturing by reference, plain inline loop,
inline and __forceinline erase helper, operator== on the entry. None put the address in rcx.
