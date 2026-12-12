
## 2r-cl07 (claude), 2026-12-12 07:10:55

Constructor of {int -1, int 0, float 1,1,1}: the original zeroes eax first and stores the 0 from a register before mov rax,rcx; every form tried (init list, body, NSDMI, sub-structs, bitfield, float 0) stores an immediate. Likely LTCG scheduling.
