
## 2r-uct3 (claude), 2026-12-19 20:42:43

# 0x140953A70

Logic settled in candidate.cpp: moves 32-byte entries into pDest (source keeps the shared empty buffer g_141D2C200 with its count raised), destroys the old range with sub_140953FE0, frees the storage through g_141F25B80 slot 4 when nCapacity >= 0.
11 bytes left: after the lock inc the original stores the source's empty-buffer pointer before loading n08; MSVC 19.28 hoists the n08 load. Tried a move constructor, field order swaps, a shared pointer local and a combined tail struct.
