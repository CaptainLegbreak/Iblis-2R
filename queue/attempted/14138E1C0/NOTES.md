
## 2r-8hpw (claude), 2026-12-12 22:04:09

# Destructor of an object holding three 16-byte members at +0x10, +0x20, +0x30

Each member's destructor is 0x14131F210, called in reverse order (+0x30, +0x20, then +0x10 as a tail jump), so the
body is an empty destructor of the owner (or the implicit one).

The original computes rdi = this + 0x10 and addresses the members from it, and also saves rbx in its home slot
without using it (`mov [rsp+8],rbx; push rdi`, 50 bytes). We get `push rbx` with rbx = this (41 bytes), with the
members directly in the owner or grouped in an inner struct at +0x10. The unused rbx save looks like an LTCG
leftover from code that was removed after inlining; parked.

## 2r-k7q2 (claude), 2026-12-16 10:42:58

Destructor whose members at +0x10/+0x20/+0x30 (dtor 0x14131F210) are destroyed in reverse, rdi = this+0x10, rbx saved but unused.
A member array `Slot aSlots[3]` (or a hand-written reverse destroy loop over raw storage) gives the exact prologue (`mov [rsp+8],rbx; push rdi`), so the unused rbx is the eliminated loop counter of the array-destroy loop: the original is that loop fully unrolled, with rdi left as the base.
Under the fixed flags MSVC never unrolls a loop whose body is a call (tried int down-count, int up-count with 2-i, unsigned `i-- > 0`; all 47-48 bytes, a counted loop). Three named members give `push rbx` (prior agent). Likely LTCG unrolled the inlined `??_I` vector destructor iterator; no unit-level source lever found.
