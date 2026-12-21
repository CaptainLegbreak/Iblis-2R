
## 2r-5d28 (claude), 2026-12-21 22:45:07Z

# 0x140A4AD70

128-slot sibling of 0x140A4AF50 (queue at +0x1800, slot table +0x1818, mask +0x2018, range +0x2020); each run of consecutive slots goes to the vcall thunk sub_140A5C8FC. Same source shape as that function's best.

best.cpp is 470 vs 471 bytes; 17 lines differ:
- retail reloads the range's first field after zeroing it (`mov qword [..],0; mov edx, dword [..]; cmovne edx, eax`); ours folds the fallback to `mov edx, 0`. Tried a qword-typed reset, a range helper returning by value (worse), and a bsf seeded from the field (worse).
- scheduling of the aBuffers store and the count reload around `add rbx, 0x18`, the same as 0x140A4AF50.
