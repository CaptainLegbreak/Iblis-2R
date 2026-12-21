
## 2r-iale (claude), 2026-12-21 02:27:29Z

FreeType cmap4 now compiles without the missing private ftcmap.h. Best 595 vs 594 bytes. At +0x1C3 the original shares the direct glyph-index calculation and places the indirect case after the epilogue. MSVC duplicates the direct calculation and changes the index registers.

Used the local TT_FaceRec and TT_CMapRec declarations and big-endian readers from the binary search sibling 0x1409E9230. Both C and C++ gave 603 bytes before changing the invalid-glyph branch. Returning zero early for an invalid non-next glyph gave 595 bytes, still with a different register allocation. Reversing the offset test and sharing a label with the final-segment fallback did not merge the duplicated arithmetic. This is a length difference, not a single mismatched byte.
