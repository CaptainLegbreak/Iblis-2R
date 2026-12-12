
## 2r-gg31 (claude), 2026-12-12 23:29:13

# 0x1410C4CD0

Reset: calls 0x14061D0E0(this+8, 0), then clears +0x10, +0x47, +0x50, +0x58, +0x60, +0x68 and copies the qword
global 0x142621E20 into +0x48. All stores match.

Frame differs: the original saves rbx in its home slot and pushes rdi, keeps this in rdi, and restores rbx straight
after the call without ever using it (69 bytes). Ours pushes rbx only (60 bytes). The unused rbx save looks like a
leftover from code removed after register allocation (likely LTCG).

Tried: the call returning a pointer, a copy of this in a local, the global through a local.
