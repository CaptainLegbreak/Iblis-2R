
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:15:44Z

# 0x141040120 (lane 2, 2r-s48u) and its Int4 twin 0x141040410
Sum of a value run {pData, nCount +8, bArray +0xC}: when bArray is 0 the result is nCount * pData[0]; otherwise
three SSE accumulators over 48-byte blocks (only when the run holds 12 ints or more), a masked tail using the
lane-mask table 0x1416D1CF0 (full mask at its start, partial mask at ((end - p) & 15) ints), then (b + a) + c.
0x141040120 also adds across lanes (shufps 0x4E, 0xB1) and reads lane 0 back through a 16-byte stack slot.
The result is returned through a hidden pointer (a type with a constructor does this).
Found: write the 12-int test as an int-pointer difference (`pLast - pFirst >= 12`), and read the vectors with
plain derefs so paddd/andps fold their loads. Left (202 vs 228): accumulator registers (original xmm3/4/5,
ours xmm0/2/3), the original copies end into r8 and keeps the cursor in rax, and the lane read goes through
the stack in the original (ours movd; a lane array or union is optimised away). In 0x141040410 the scalar
branch (four imuls) gets SLP-vectorised by our compiler (pmulld with an __isa_available check).
