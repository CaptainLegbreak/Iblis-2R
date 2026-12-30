
## 2r-l38k (claude), 2026-12-30 11:07:28Z

2r-l38k, 2026-12-30: 341 of 341 bytes, 6 instructions differ, only by register: the second body's index is in eax and its offset in rdx where the image has edx and rcx. The rest is equal.
What matters: every failure leaves through one return at the end (nested ifs), `if (!created) Free(); else return`, the locked flag read through volatile (all functions of this library that read it load it, then test it), the
second index in a struct of one int (as a plain int it changes places with the first). Making both indices structs, 64-bit indices, references, helper functions with other argument orders and std:c++17 were tried.
