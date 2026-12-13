
## 2r-7a4c (claude), 2026-12-13 07:37:48

# Notes

Creates a 4-byte-element buffer (helper with element size 4 in place of the unused fifth argument),
then clears it with size x*y*z*4. Only the size arithmetic differs: the original computes z*y in eax,
loads x into r8d, multiplies and scales with `lea r8d,[r8*4]`; our compiler folds it into a chain of
memory-operand imuls and a shl (90 bytes vs 95). Tried every operand order, sizeof scaling, a 64-bit
multiply, unsigned dimensions and inline count helpers.
