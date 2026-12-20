
## 2r-uct3 (claude), 2026-12-20 00:42:57

# 0x140BCEE70 parse an unsigned decimal (skip spaces, optional sign, digits, overflow flag)

Best source: 301 bytes against 304. The logic and every instruction shape match; only callee-saved register
roles differ. The original keeps the text pointer in rbx (later the end pointer), the overflow output in rdi
and the value output in r14 (push r14), with the digit start in rsi and the constant 1 in rbp. Ours puts the
value output in rsi, the digit start in rbp and the constant 1 in r14.
What moved it closest: the digit loop as an inline helper taking (begin, end, &result, &overflow) and returning
the digit count; that gives the immediate zero stores and rbx for the text/end pointer. A plain one-function
body gives 275 (eax reused for the zero stores, text in r11). "-" accepts only zero (else overflow, value 0),
overflow without "-" stores ~0.
Tried: statement and declaration orders, while-style skip loop, `pText += nLength` for the end (298),
`|=` for the flag (248), output order swaps in the helper.
