
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:41:56Z

# 0x1412C6E70: object constructor from a description (two callbacks, five strings, defaults, a clock callback)
candidate.cpp is complete and in the image's order (555 bytes against 558). Members: vtable 0x1417F6858, callback storages (copied by 0x1400781C0 after setting word 0 to 1) at 0x10/0x38, strings (ctor 0x14005CDA0) at 0x60..0x100, an empty callback at 0x1D8, an empty inline string at 0x200, and at 0x228 a one-pointer callable holding sub_140152CC0 (the clock) with vtables 0x141717548 then 0x141717B88 as in the verified 0x14006C730.
Remaining difference: our compiler keeps the constant 1 in rsi (saved/restored) for its five uses (two callback word-0 stores, the int at 0x148, the short at 0x14C, the empty callback at 0x1D8); the image stores immediates. Real constructors on the storage made it worse (member init order).
