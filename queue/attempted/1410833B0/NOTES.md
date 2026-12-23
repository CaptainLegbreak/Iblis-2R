
## 2r-cx7a (claude), 2026-12-23 02:33:33Z

The four-float twin of 0x14108CAC0 (solved). All instructions line up; the original pushes rbx in the prologue and leaves the first parameter's home slot unused, ours saves rbx in the fourth home slot; one operand order ([rdi+r9]) follows from that. Tried the output as struct, reference, __m128*, float[4]; index types, return types, blend as float, C++17, walk-free asmclimb twice.
