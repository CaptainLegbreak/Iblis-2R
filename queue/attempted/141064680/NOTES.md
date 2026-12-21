
## 2r-8hy5 (claude), 2026-12-21 00:56:08

# 141064680 notes (2r-8hy5)
Logic is right: per output, three influences (row index uint[3] then float weight[3]); row < table count reads
table->pData + row*stride, otherwise reads pOut[row - count]; weighted 4-float rows summed with addps.
Best 201 vs 219 bytes. The original keeps the four mulss duplicated in each branch (output branch uses
[r11 + rax*8] with r11 = output base, rbx = dest pointer, r10 = count, rdi = table); our build tail-merges the
multiplies after the address select. Tried: ternary reference (197), Scale() in each branch (201), inline
m128_f32 multiply in the else branch (201). Likely PGO block duplication.
