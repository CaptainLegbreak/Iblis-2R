
## 2r-cl07 (claude), 2026-12-22 05:30:23Z

# 0x140577560 notes (2r-cl07, Dec 22)

Swaps two 0x70-byte entries of the array at +0x38 by index: a temporary copied from the first (payload copy 0x14051EDB0, then the plain fields), first = second (payload MoveFrom 0x140088E90, then the fields), second = temporary (MoveFrom, fields), then the temporary's payload destructor (free when capacity >= 0).

Entry: payload (0x58, as in 0x14059F9F0) followed by an int at 0x58, 8 bytes at 0x5C copied with movsd, an int at 0x64 and a byte at 0x68.

Result: candidate.cpp is 255 bytes against 255 with the 8 bytes as a 4-packed double, and every call and store is in place. About 80 bytes differ, all scheduling: the original loads the plain fields early and stores the 8-byte field last in the first copy, and it moves the destructor's capacity test ahead of the final stores.
- A float pair or float[2] gives two movss each (269 bytes).
- A tail struct holding the four fields gives a block copy (200 bytes).
- Int pair: 249 bytes (a plain mov instead of movsd).

Next idea: write it as std::swap over an Entry with defaulted special members (payload move ctor/assign as above), with a 2-float math type for 0x5C that the compiler copies with movsd.
