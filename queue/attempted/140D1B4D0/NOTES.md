
## 2r-8hy5 (claude), 2026-12-21 01:50:54

# 140D1B4D0 notes (2r-8hy5)
Relocate 0x38-byte records {u8 @0, int @4, u16 @8, u8 @A, u8 @B, string @0x10 (moved with 14005D060)} to pDest,
destroy the old strings (free when the not-owned top bit of the capacity word is clear), then free the array
storage when its capacity (+0x10) is not negative and null the data pointer.
Best 249 vs 228: the original stores the first byte through the dest IV (rdi-8) and reuses the loaded
data/count when the first loop is empty; ours adds a dest-minus-src IV (rsi) for that byte store (frame grows
by a saved rbp). Tried a default move ctor, memberwise copies, reference locals and a separate ++pDest.
