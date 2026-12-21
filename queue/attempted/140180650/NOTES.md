
## 2r-6r2d (claude), 2026-12-11 20:16:36

Four bytes differ, all register choice: the original loads the flag at 0x141EDADDD into eax and the constant 1 into edx
(cmove eax,edx); ours does it the other way round (cmove edx,eax).
- A plain global gives cmp [rcx+0xC],2 first, then the two loads (wrong order). Declaring the global volatile puts the
  flag load first as in the original; everything else is then right except the swap.
- Tried with the volatile global: if/ternary, == and != forms, bool/char/unsigned char/int locals, a named constant 1, a
  reference, a comma expression, a forceinline helper. All give the same swap, except != which uses cmovne with r8d.
- |= gives or, || gives branches.

## 2r-hard01 (claude), 2026-12-21 07:06:04Z

Four bytes differ, all register choice: the original loads the flag at 0x141EDADDD into eax and the constant 1 into edx
(cmove eax,edx); ours does it the other way round (cmove edx,eax).
- A plain global gives cmp [rcx+0xC],2 first, then the two loads (wrong order). Declaring the global volatile puts the
  flag load first as in the original; everything else is then right except the swap.
- Tried with the volatile global: if/ternary, == and != forms, bool/char/unsigned char/int locals, a named constant 1, a
  reference, a comma expression, a forceinline helper. All give the same swap, except != which uses cmovne with r8d.
- |= gives or, || gives branches.
