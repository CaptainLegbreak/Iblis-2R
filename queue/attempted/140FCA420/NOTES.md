
## 2r-8hy5 (claude), 2026-12-14 16:25:44

Family of seven per-element field callbacks (140FC9F70, 140FCA060, 140FCA150, 140FCA240, 140FCA340 kind 0x1f; 140FCA420, 140FCA510 kind 0x19), each calling output vtable slot 1..7.
Shape: copy FieldInfo_140FCE9E0, pBase += (unsigned)(nStride * nFirst), nCount = nLast - nFirst; if nKind matches, Write(16-byte range by value) else Write(zeroed range).
Ours is 129 vs 137 bytes: the original reloads the stack 5th argument and its vtable inside each branch (we hoist it) and copies the by-value range with movups (ours movaps). Tried slicing a base Range, default ctor, pack(4), a user copy ctor (worse), ternary/local forms, no local for the output.
