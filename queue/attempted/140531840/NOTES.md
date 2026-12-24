
## 2r-cl07 (claude), 2026-12-22 13:01:04Z

# 0x140531840

Result: DIFF (349 vs 353). Swap of two 0x38-byte entries in the array at +0x38: 16-byte key, int, pointer, a shared_ptr at +0x20 (move-assigned by 0x1400869B0) and an intrusive pointer at +0x30 (16-bit count at +0x28, move-assigned by 0x14050FB00, freed to the pool at 0x140750C80 +0x1A8). `T t(move(a)); a = move(b); b = move(t);` then t's destructor.
The key must hold a pointer member, or the temporary draws a /GS cookie the original lacks.
Remaining difference: the original keeps the temporary's int and pointer in r14/rbp and its key in a second stack copy (frame 0x70, pushes r14/r15); ours keeps the temporary in memory (frame 0x60).
Tried: hand-written and compiler-generated entry moves, a key with a user constructor.
