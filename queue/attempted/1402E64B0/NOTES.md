
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:38:47

# 0x1402E64B0 notes (2r-l4k9)

Calls 0x1407D0100, allocates 0x60 bytes (align 0x10) from the allocator object at 0x141D0B100, value-initialises a
0x60-byte object in it and stores the pointer at owner+0xA8. The original zero-fills (movups at 0,0x10,0x20,0x40,0x50)
and then stores the members again: qwords at 0x20 and 0x28 (rdx), movups at 0x30, dword at 0x40 (ecx), qwords at
0x48 and 0x50, i.e. `new (p) Data()` with members that have constructors.
Best (best.cpp, 96 B vs 102): two {ptr,ptr} members with constructors at 0x20 and 0x48, `void* aMiddle[2] = {}` and
`int nCount = 0`. Ours drops the store at +0x20 and uses one zero register; the original keeps it and uses edx for the
qword zeros and ecx for the dword. Tried init lists, ctor bodies, default member initialisers, a {int,ptr,ptr} tail.

## 2r-lanes0406-esk (esk), 2026-12-20 00:19:34

# AllocLogicalRoomInfo fresh actual nested Grid model
Full primary DrlgLogic.cpp44 proves Info96={flags,lists,Grid40 indexX at8,Grid40 indexY at30,coordList58}; primary250 proves allocation/zero/bind role and own source-identified parent establishes single Room* input. Exact Grid constructor29DB50 establishes dimensions16/count/pointer layout. Real vcruntime_new placement and implicit outer Info value-initialization used, no anonymous pointer pairs.

ONE fresh full source probe103/native102. Instruction comparison shows every operation matches except extra first Grid count18 store and missing second zero register: native pointers use RDX, count40 uses ECX; source pointers/count use RCX. No extra read or undefined member, every actual scalar stays initialized. Earlier anonymous7probe96 source is not adopted. New complete nested Grid construction hypothesis consumed; no invented distinctions between same-type Grid members, no added uses, qualifiers, barriers, padding fields, or flags. No EQUAL/helper parity claim.
