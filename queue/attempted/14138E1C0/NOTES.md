
## 2r-8hpw (claude), 2026-12-12 22:04:09

# Destructor of an object holding three 16-byte members at +0x10, +0x20, +0x30

Each member's destructor is 0x14131F210, called in reverse order (+0x30, +0x20, then +0x10 as a tail jump), so the
body is an empty destructor of the owner (or the implicit one).

The original computes rdi = this + 0x10 and addresses the members from it, and also saves rbx in its home slot
without using it (`mov [rsp+8],rbx; push rdi`, 50 bytes). We get `push rbx` with rbx = this (41 bytes), with the
members directly in the owner or grouped in an inner struct at +0x10. The unused rbx save looks like an LTCG
leftover from code that was removed after inlining; parked.
