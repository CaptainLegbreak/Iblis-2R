
## 2r-c104 (claude), 2026-12-20 14:13:45

# 0x1407E4F50 (constructor of a 0x4D8-byte object, vtable 0x14166C6D0; inline vector at +0x38 with storage at +0x50, capacity word 0x8000000000000006)

candidate.cpp writes every store the original makes (generated from the disassembly) as plain assignments in
the original order, but MSVC reschedules them (constant stores hoisted). The original order looks like member
sub-objects constructed in declaration order (e.g. +0x388..+0x3A0 zeroed then +0x380 = 1; same for +0x3A8 group),
so the next try is real member types with constructors/default initialisers.
