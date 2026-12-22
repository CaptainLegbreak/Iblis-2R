
## 2r-6yyw (claude), 2026-12-22 18:31:29Z

# 0x140C49E50 (2r-6yyw)

Three-way compare (0 less, 1 equal, 2 greater) of two entries of the 0x98-byte
array at context+0x1E188 by index (first by reference, second by value). An entry
that is not usable (flags +0x90, +0x78, and its package at context+0xD3B18,
stride 0xDB0, flags +0xDA8, +0x68) sorts last (2) or first (0). Usable entries
compare package names with sub_0000000140BC5FB0, then build a stack protobuf
version message (vtable g_00000001417CBF80, metadata dtor sub_0000000140A7CCF0,
has-bits 7, fields major/minor/patch from entry +0, +0xC, +8) and compare it with
the second entry's 64-bit major, minor and patch.

candidate.cpp is 394/400. /GS appears once has-bits is an array (protobuf's
HasBits<1>). Remaining differences:
- the original keeps the package array base and the first package offset in
  separate registers ([rcx+r9+disp]); ours adds them;
- after the name compare the original keeps r = (c != 0) + 1 and tests r == 1,
  and zeroes has-bits plus cached size with one qword constant store; ours folds
  r == 1 into c == 0 and reuses eax (known zero) for the cached size;
- rdi is saved in the rdx home slot in the original, the r9 slot in ours.
Tried: Order as (a != b) + 1, as a ternary, as b < a, with an int and a template
form; IsUsable through a local package pointer or by index twice.
