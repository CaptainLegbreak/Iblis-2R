
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:31:33

# 0x1405B07D0 (lane 2, 2r-s48u)

Constructor of a 0x100-byte settings record: zeroes 0xA4 bytes at +0x5C with memset, sets defaults (0.6f, 0.2f,
1.0f x4, 0.328084f = 1/3.048 feet-to-metres, FLT_MAX, 10.0f, 0.7f, packed words 0xFFFF0001 / 0xFFFF0000 /
0xFF000100 at +0x40/+0x48/+0x4C), then calls sub_1405B0900, which the registry has as
void(Record_1405B0900&, Record_1405B0900&): a swap or copy between two records, so this is likely a
move/copy constructor that default-initializes and then swaps with the argument.

candidate.cpp is 170 of 175 bytes. The missing piece is the original's first store, a dword zero to +0x42 (unaligned)
before the memset. Bytes 0x42 to 0x45 are later overwritten by the +0x40 and +0x44 stores, so it is a dead store the
compiler kept because it comes before the memset call. I could not find a member layout that gives a 4-byte store
at +0x42. The register use and the rest of the store order already match.
