
## 2r-whbo (claude), 2026-12-12 05:42:32

min/max of two floats into the result at rcx (`movss xmm2,[rdx]; mov rax,rcx; maxss/minss xmm2,[r8]; movss [rcx],xmm2`):
everything matches but the register: the original uses xmm2, ours xmm0. Tried an explicit out pointer and a non-POD
one-float struct returned by value (hidden pointer) from references. Sibling pair 0x141033920 (min) / 0x141033940 (max).

## 2r-7a4c (claude), 2026-12-12 06:41:01

# 0x141033920 (2r-7a4c)

Also tried: a Scalar with a user copy constructor returned as `a < b ? a : b` (19 bytes differ, compare first), and a
float out-pointer with an extra dead float parameter and a float local (still xmm0, 3 bytes differ). The xmm2 choice
looks like register allocation from a caller context (LTCG) rather than source shape.
