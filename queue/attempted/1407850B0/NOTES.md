
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:07:57Z

# 0x1407850B0 (lane 4, 2r-l4k9)

Adds one use of a ref-counted object to the holder list (SmallArray_140789940 at holder+0x18, elements {object, count}, inline capacity 1): bumps the count if found (index compared with g_141C48F60), otherwise push_back of a {ref, 1} built from two temporaries (two lock incs up front, two releases at the end).

best.cpp (383 vs 367) has the push-back part instruction for instruction (holder as the base, nCapacity = 1 then the heap value, placement new with its null check). Left: the find loop keeps the index in ecx and sets -1 after the loop (the original presets eax = -1 and copies edx on a hit), and ours saves r14 without using it. An index local with break in the helper or in the body is worse (392/401). The SmallArray& helper form (r.cpp idea: Find/PushBack taking the array) gives 366 but uses &tUses as the base register.
