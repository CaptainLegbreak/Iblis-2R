
## 2r-cl07 (claude), 2026-12-21 06:14:16Z

# 0x1406ABFE0 notes (2r-cl07)

Scalar deleting destructor in the 0x140CE24A0 family (same base 0x140675420, size 0x228): frees the texts at 0x200
and 0x1D8 (negative capacity = not owned), releases the members at 0x1C0 (0x14065AE60) and 0x1A8 (0x14005CC30),
destroys the base, then frees by the flags. candidate.cpp has every call in order (200 vs 205 bytes). Left: the
original restores rbx at each return instead of right after the base call (the template 0x140CE24A0 restores it
early, as ours does). Tried: plain calls, and real member/base classes with their own destructors.
