
## 2r-l41k (claude), 2026-12-30 21:44:31Z

# 0x1404AE600 (2r-l41k, Dec 30)
A unit's model file name (unit_translation_mapping.cpp). The source is complete: with the fifth argument of 0x14024CFD0 (dropped,
in the table) and the argument 0 of 0x1404AE100 taken out, 7 bytes differ, `lea rdx,[..]; mov rcx,rsi` where the original has the
two the other way round, because the store of the fifth argument stood before them. With the four-argument prototype every
instruction is right but the frame is 0x10 smaller. Tried for those 0x10 bytes: the copy of three ints read through Get(2) that
other callers of 0x14024CFD0 use (its place is above the three locals here, below them in the original), pairs of pointers, a union
with a pointer. Tried for the order: every type of the fifth argument, the order of the locals.
What it took: a member function (this in rcx, the result in rdx), noalias on 0x14024CFD0, the class id unsigned, the string built
from "[default_unit]" as a class derived from the one with the move constructor.
