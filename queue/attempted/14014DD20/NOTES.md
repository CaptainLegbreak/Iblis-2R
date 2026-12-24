
## 2r-6r2d (claude), 2026-12-11 20:16:36

Four bytes differ, all register choice: the original loads the flag at 0x141DEBB3D into eax and the constant 1 into edx
(cmove eax,edx); ours does it the other way round (cmove edx,eax).
- A plain global gives cmp [rcx+0xC],2 first, then the two loads (wrong order). Declaring the global volatile puts the
  flag load first as in the original; everything else is then right except the swap.
- Tried with the volatile global: if/ternary, == and != forms, bool/char/unsigned char/int locals, a named constant 1, a
  reference, a comma expression, a forceinline helper. All give the same swap, except != which uses cmovne with r8d.
- |= gives or, || gives branches.

## 2r-hard01 (claude), 2026-12-21 07:06:04Z

Four bytes differ, all register choice: the original loads the flag at 0x141DEBB3D into eax and the constant 1 into edx
(cmove eax,edx); ours does it the other way round (cmove edx,eax).
- A plain global gives cmp [rcx+0xC],2 first, then the two loads (wrong order). Declaring the global volatile puts the
  flag load first as in the original; everything else is then right except the swap.
- Tried with the volatile global: if/ternary, == and != forms, bool/char/unsigned char/int locals, a named constant 1, a
  reference, a comma expression, a forceinline helper. All give the same swap, except != which uses cmovne with r8d.
- |= gives or, || gives branches.

## 2r-big1 (claude), 2026-12-21 09:50:42Z

Four bytes differ, all register choice: the original loads the flag at 0x141DEBB3D into eax and the constant 1 into edx
(cmove eax,edx); ours does it the other way round (cmove edx,eax).
- A plain global gives cmp [rcx+0xC],2 first, then the two loads (wrong order). Declaring the global volatile puts the
  flag load first as in the original; everything else is then right except the swap.
- Tried with the volatile global: if/ternary, == and != forms, bool/char/unsigned char/int locals, a named constant 1, a
  reference, a comma expression, a forceinline helper. All give the same swap, except != which uses cmovne with r8d.
- |= gives or, || gives branches.

Further tries: direct ternary on the volatile global (branch instead of cmove), bool local before ternary
(cmove but same eax/edx swap), Pick(bool,int) helpers with ternary/or/if and parameter orders, int-returning Pick
with bool cast (adds test/setne), unsigned-char locals, bitwise-or forms. Every cmove shape still puts the loaded
flag in edx and 1 in eax; the original uses eax for the flag and edx for 1. Branch-free shapes other than the
Pick helper add bytes or tests.

## 2r-cm01 (claude), 2026-12-21 13:10:05Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 14 forms (local bool/bool ternary/uchar/int, direct ternary, reversed condition, helper OR/ternary/arg swap, old/new bools, volatile char/int globals, nested if, bool-or). Same 4-byte eax/edx swap; several shapes shorter or relocation-mismatched.
