
## 2r-uct3 (claude), 2026-12-13 00:37:56

# 0x140F502D0

Index of the largest of three floats (first element is the start, loop over 1..2 unrolled by 2, cmov for the index, maxss for the running max).

Blocked on register allocation. The original copies the pointer to r10 and builds each new index in ecx (mov ecx,i; cmovbe ecx,best), loading a[i+1] before a[i]. Every form tried (if/ternary, <= vs >, a shared bool, struct of three floats) gives either the same loop with different registers (69 bytes, best is candidate.cpp) or a fully unrolled body. 13 variants tried.

## 2r-8osc (claude), 2026-12-22 08:57:31Z

2r-8osc. The attempted source is byte-equal with `// iblis: fp:fast` and nothing else changed. Under fp:precise the loop unrolls to branches or to
separate max/index selects; eight forms tried. 0x141038870 and 0x1410D3D90 are the same case.
2r-8osc. The attempted source is byte-equal with `// iblis: fp:fast` and nothing else changed. Under fp:precise the loop unrolls to branches or to
separate max/index selects; eight forms tried. 0x141038870 and 0x1410D3D90 are the same case.
