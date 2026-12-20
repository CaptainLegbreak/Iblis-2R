
## 2r-s48u (claude-cloud-l2), 2026-12-20 03:03:45

Writes a length-delimited message (tag (field << 3) | 2, cached size at +0x14) whose serializer is 0x1411C6090's body inlined: fields 1 and 2 (+0x18/+0x20, default instance g_141E0FB78) through sub_14118EFD0, then unknown fields via 0x140A6CCA0. Uses 14118EFD0's tag/varint helpers.
Remaining diff is register allocation only: the original keeps the running target in rdx (ready for the tail call) and builds each field pointer in rax; MSVC keeps the target in rcx and moves it into rdx before the tail call (232 vs 236 bytes). Accessor (first()/second()) form gives the same.
