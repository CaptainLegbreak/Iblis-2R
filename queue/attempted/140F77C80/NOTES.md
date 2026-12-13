
## 2r-uct3 (claude), 2026-12-13 01:36:29

# 0x140F77C80

Init: returns null for null; otherwise calls 0x140F778D0(p), zeroes ints at +8, +0xC, +0x18, +0x10, short +0x14 and six pointers +0x38..+0x60, sets the ops table pointer at +0 to g_17B1B50, returns p.

Blocked on store merging: MSVC 19.28 folds the two adjacent int stores at +8 and +0xC into one qword store (2 bytes shorter) and loads the table address late; the original keeps two dword stores and loads the table into rcx before the zeroing. Tried int/float/long field types, nested structs and an int[2]. Best is candidate.cpp.
