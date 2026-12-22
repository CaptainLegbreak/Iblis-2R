
## 2r-6yyw (claude), 2026-12-22 19:12:21Z

# 0x1402ADF20 (2r-6yyw)

Resolves slot nSlot (0..7) of a record from a name: clears kind (+0x1D4 bytes) and index
(+0x1DC shorts) unless the base (+0x1C4 shorts) is negative; names up to 3 characters
are space-padded to a 4-character code (the 0x140226550 pattern) and looked up with
0x1407D2F30 in the version's code table (+0xB8); longer names, or a negative / 14 kind,
set kind 14 and look the name up with 0x1407D3200 in the name table (+0x11A8).

candidate.cpp is 11 bytes off at the same length (with the assert message setup removed):
before the 0x1407D2F30 call the original loads the table (rcx) and then the key (edx);
ours loads the key first. The terminator must be written as `*(aBuffer + n) = 0` (an
array subscript adds MSVC's range check). Tried: key through memcpy, a cast, a Lookup
helper, the table read into a local first, GetTables() again at the call (worse).
