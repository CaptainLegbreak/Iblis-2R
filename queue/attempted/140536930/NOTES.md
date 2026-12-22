
## 2r-c104 (claude), 2026-12-22 12:04:35Z

std::transform into a vector's back_inserter: each 8-byte value goes through 0x14052EF10 (hidden result, 16 bytes: {u64, bool}) and is
appended. best.cpp: 127 of 127 instructions; what differs is one register: the new element's place is in rcx in the original, rdx in ours
(after the growth code, `mov rcx, [rdi+8]; add rcx, rcx`). Model: 0x140536F30, the same loop without the call.
Tried: eleven spellings of the place, copy and move, C++14, nested members, functor by pointer and reference, loop forms.
