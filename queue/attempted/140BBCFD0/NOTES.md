
## 2r-5d28 (claude), 2026-12-12 23:43:49

Aligned allocation: nAlign = max(8, nAlignment); block = sub_141585E48(nSize + 8 + nAlign) (a jump thunk, likely malloc);
returns ((block + 8 + nAlign) & ~(nAlign - 1)) with block stored at [-8]. The 2r-5d28 best is 6 bytes off, scheduling only:
the original computes the mask (lea rax,[rbx-1]; not rax) before the sum (lea rcx,[rbx+8]; add rcx,rdx) and ands into the mask register.
Tried: ternary max (gives the right cmova), the mask in a separate variable before/after, ~m & sum operand orders, char* arithmetic
(gives neg instead of not), an AlignUp helper, mask variable m = nAlign-1 with (block + 8 + m + 1) & ~m (mask first but lea rax,[rcx+9]).
