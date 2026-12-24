
## 2r-9zy1 (claude), 2026-12-20 14:00:12

# 0x1410A2F90: fetch a message's bytes into a string, parse it, hand it on

candidate.cpp: an inline Blizzard string (16-byte buffer, freed through sub_0000000140B3AC60 unless inline),
sub_00000001410AF3D0(source, -, &string) (rdx dropped by LTCG: build/ltcg_dropped_args.json, manual entry), the
message whose deleting destructor is 0x1411E3F00 constructed and destroyed inline (vtable 0x1416FC440, unknown
fields at 8, has-bits/cached size at 0x10, a RepeatedPtrField at 0x18, 1 at 0x30, 0 at 0x38, 0.0f at 0x3C),
sub_0000000140A04120(data, size, &message) (parse from array), sub_00000001410A7B40(id, -, &message, value) (rdx
dropped likewise). 305 vs 313 after the LTCG pass; the stack layout of the string, message and cookie is the
original's.
Residue: the original keeps the id in edi (and then the result in dil) and the value in ebx, ours the other way;
the original saves rsi and r14 in caller home slots (+0x10, +0x18 above the return address), ours in its own frame
(0x10 more frame); the string's constructor stores pData before the capacity in the original.
