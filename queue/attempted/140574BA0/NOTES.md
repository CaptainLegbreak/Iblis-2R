
## 2r-6yyw (claude), 2026-12-12 05:17:34

A swap of two ints in the array at +0x38 (`tmp = a[j]; a[j] = a[i]; a[i] = tmp` shape). Closest (12 bytes, best.cpp): value of a[nSecond] loaded first. The original allocates the value to ecx, &a[nSecond] to r9 and &a[nFirst] to rdx (reusing the parameter registers), and stores a[nFirst] before a[nSecond]; ours uses r9d/r8/rcx and stores a[nSecond] first. Tried: a template Swap (both argument orders), references, pointer locals, both values into locals then two stores, C++17.
