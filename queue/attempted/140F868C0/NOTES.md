
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:37:13

# 0x140F868C0 (lane 3, chat 2r-djd1)

Factory: allocates 0x50 bytes (hook g_0000000141DE7268 or sub_1407E2F70), and on success runs sub_140F86600 on it,
clears ints at 8/0xC/0x18/0x10, qwords 0x38/0x40/0x48, short at 0x14, sets vtable g_00000001417B5B10.

Best: 106 vs 108 (candidate.cpp: placement new with a noexcept operator new gives the separate null-path epilogue).
Only difference: the original stores the ints at 8 and 0xC as two dword stores; ours merges them into one qword store.
Tried: float at 0xC (still merged), nested range struct with ctor (135), plain if-forms.
