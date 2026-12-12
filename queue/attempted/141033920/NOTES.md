
## 2r-whbo (claude), 2026-12-12 05:42:32

min/max of two floats into the result at rcx (`movss xmm2,[rdx]; mov rax,rcx; maxss/minss xmm2,[r8]; movss [rcx],xmm2`):
everything matches but the register: the original uses xmm2, ours xmm0. Tried an explicit out pointer and a non-POD
one-float struct returned by value (hidden pointer) from references. Sibling pair 0x141033920 (min) / 0x141033940 (max).
