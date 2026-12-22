
## 2r-6yyw (claude), 2026-12-22 19:10:53Z

# 0x140FC4C80 (2r-6yyw)

Sibling of 0x140FC2FC0 (see its NOTES.md): same counted reference to source->pOwner->+0x1C8,
same converter lookup and the same fallback copy of 2-float elements, but the converter's
slot 6 takes (&dstDescriptor, srcStream (4th argument), 3rd argument, two stacked ints).

candidate.cpp (adapted from 0x140FC2FC0's best source) is 400/409 with the same
differences as that function: the original's frame saves rbx/rbp/rsi in home slots 8,
0x18, 0x20 (never 0x10) and pushes rdi, r12-r15; the element copy is two movss pairs;
the reference temporary's null path is out of line. Probably solved together with
0x140FC2FC0. (A by-value pointer wrapper for the second argument did not free its home
slot either.)
