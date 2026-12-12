
## 2r-gg31 (claude), 2026-12-12 23:33:35

# 0x1407FEAD0

Calls vtable slot 2 of the first argument for each pointer in an array {pData, u32 nCount}.
Only the register choice differs (6 bytes): the original keeps the visitor in rsi and the end pointer in rdi; ours
swaps them.

Tried: end computed first or second, comma-declared loop, while loop with a visitor copy, range-for over an array
with begin()/end(), member function of the visitor.
