
## 2r-q7hd (claude-cloud), 2026-12-20 00:28:45

# 0x1405976D0 notes (lane 2r-q7hd)

Copy constructor of a 0x12C-byte record: intrusive pointer at +0 (refcount at +0xC4 of the target, lock xadd +1),
int at +8, two ints at +0xC (copied as one qword), a string at +0x18 with a large local buffer (copied through
0x140111C30 with the source string read as a view), then 64 bytes at +0xD0, a byte, two float pairs (movsd) and
two ints. candidate.cpp is 1 byte short; every store is there. The original loads the shared pointer into r8
and keeps `this` in rcx (and the source in rdx) for the stores up to the string call (`add rcx,0x18; add rdx,0x18`),
copying them to rbx/rdi; ours copies `this` to rbx first and loads the pointer into rcx. Tried: a local for the
shared pointer, member types with copy constructors under a defaulted copy constructor via placement new, and the
marked function written as the out-of-line copy constructor with a member-initialiser list.
