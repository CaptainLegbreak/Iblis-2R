
## 2r-7a4c (claude), 2026-12-21 05:45:59Z

# 1404CB1A0 — std::merge (VS2017 _Merge_unchecked) of object pointers, key at +0x130 descending then name

candidate.cpp is 11 bytes off: only a register swap. The original keeps _First1 in r11 and _Dest in r10;
ours keeps _First1 in r10 and _Dest in r11. Everything else matches: the comparator takes `T* const&`
(so *_First1 loads first), the key test is `!=` then `>=` (setae), and the name compare is an inlined
strcmp loop (first chars read before the loop). The tails go through memcpy.

Tried without effect: the comparator by reference (`_Pr&`), moving ++_Dest out of the branches (277 bytes),
and an inline merge template called from a wrapper (253 bytes).
