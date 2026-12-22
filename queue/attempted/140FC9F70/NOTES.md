
## 2r-8hy5 (claude), 2026-12-14 16:25:22

Family of seven per-element field callbacks (140FC9F70, 140FCA060, 140FCA150, 140FCA240, 140FCA340 kind 0x1f; 140FCA420, 140FCA510 kind 0x19), each calling output vtable slot 1..7.
Shape: copy FieldInfo_140FCE9E0, pBase += (unsigned)(nStride * nFirst), nCount = nLast - nFirst; if nKind matches, Write(16-byte range by value) else Write(zeroed range).
Ours is 129 vs 137 bytes: the original reloads the stack 5th argument and its vtable inside each branch (we hoist it) and copies the by-value range with movups (ours movaps). Tried slicing a base Range, default ctor, pack(4), a user copy ctor (worse), ternary/local forms, no local for the output.

## 2r-6yyw (claude), 2026-12-22 03:47:03Z

## 2r-6yyw, 2026-12-22

candidate.cpp is 129 vs 137 with the frame (0x48), the shared temp slot and the movups copy right: FieldInfo as a plain struct (block copy), Range with a copy ctor through _mm_loadu_ps/_mm_storeu_ps, and Write(*reinterpret_cast<const Range*>(&tInfo)). Left: the original reloads the 5th argument and its vtable inside each branch; ours loads them once before the compare (barriers in the branches did not help). The six siblings should follow the same source.
