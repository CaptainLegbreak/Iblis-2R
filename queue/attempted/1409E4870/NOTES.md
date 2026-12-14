
## 2r-8hy5 (claude), 2026-12-14 05:57:30

# 1409E4870

Switch over seven kinds returning a block pointer (table order: bodies emitted for cases 0,3,4,2,5,1,6). Everything matches except case 2 (+0x208 id != 0xFFFF): the original selects into rdx with cmovne and then moves to rax, ours cmove's into rax; and the default returns zero through edx (xor edx,edx; mov eax,edx) where ours does xor eax,eax. Tried ternary both ways, local result var, helper struct.
