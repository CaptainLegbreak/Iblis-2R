
## 2r-8osc (claude), 2026-12-21 21:44:04Z

Reserve of a global vector (data 0x141E4EB40, size ..48, capacity ..50 with bit 63 = storage not owned) of 16-byte
{qword, qword} elements; the grown block comes from 0x1408DC8A0 (first argument passed through unused).
Same length (186), 15 bytes differ: only the copy loop's registers. Original: dest rcx, end rdx, both temporaries rax.
Ours: dest rdx, end r8, first temporary rcx. Tried: member stores, an element copy ctor with placement new, an inline
CopyRange helper, while/for forms, a vector struct over the first global (+2 bytes: bt instead of test), C++17,
0x1408DC8A0 defined static noinline in the unit.
