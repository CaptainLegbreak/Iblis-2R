
## 2r-whbo (claude), 2026-12-13 07:24:10

Destructor: member at +0x80 (~sub_1407EA5F0), intrusive shared pointer at +0x78 (lock xadd -1 on +8, virtual slot 1 on the last ref), then a 2-element member array at +0x68 (~sub_1407EA300, reverse loop).
The candidate (members with destructors, the shared release as a member's inline dtor reading the pointer into a local) is equal except 2 bytes: the original saves rbx in rdx's home slot ([rsp+0x10]) and ours in rcx's ([rsp+8]). This is the open home-slot-order family in docs/MATCHING_LESSONS.md. A free-function wrapper with an extra parameter calling an inline destructor did not inline the dtor.
