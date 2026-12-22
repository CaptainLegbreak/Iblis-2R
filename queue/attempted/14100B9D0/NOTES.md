
## 2r-cx7a (claude), 2026-12-22 12:54:20Z

Whole logic written; instruction score 65 of about 110, 421 vs 401 bytes. What is right: the /GS cookie (the negated vector is written through a float pointer in a loop), the fill with rep movsd from the first element, the id read again after the flush, stride * index. Left: the original reads the no-id global, the data pointer, the stride and the -0.0 mask (a scalar movss, xorps with it) once in the loop's preheader and keeps the last id in eax, the vector's record in rdx, all in volatile registers; ours keeps the last id in r9d and has the mask as a memory operand inside the loop.
