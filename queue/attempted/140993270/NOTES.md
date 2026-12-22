
## 2r-cl07 (claude), 2026-12-22 07:21:51Z

# 0x140993270 notes (2r-cl07, Dec 22)

EmplaceBack on an engine array {data, count +8, capacity:63 +0x10}: it grows through sub_140993320(array, capacity + 1) when full, zeroes the new 0xB0-byte record with memset, then sets its defaults: +0x70 = -1, +0x10/+0x18/+0x30..+0x58 = 0, +0x6C (short) = 0, +0x74 = 1, +0x78 = 1, +0x80 = 1, +0xA8 = 0xF. It bumps the count and returns the record.

candidate.cpp (`new (p) Record()` on a record with default member initialisers) gets everything except the zero stores after the memset: the original keeps all eight explicit zeros, and MSVC here drops them as dead. Member classes with their own constructors did not keep them either. This is the same "redundant zeros kept after zeroing" behaviour as the 0x140E16FC0 layout-builder family (released today). Whatever makes the original keep them (probably a constructor from another module, inlined at link time) is unsolved. Fix one and port to the other.
