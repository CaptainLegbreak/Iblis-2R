
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:06:26

# 0x1401121C0 (median of three with a callback comparator)

Logic exact (same tree as the verified 0x140B72200). Comparator struct {int (*fn)(void*, void*, int, int) +0; int +8; int +0xC}, called fn(*x, *y, [+0xC], [+8]).

Left (171 vs 173): after the first call the original loads the callback into r10 before `test eax,eax` and calls r10 on both branches; reading the callback into a local in the comparator gives the same hoist but in rax, loaded after the test. Without the local every call is `call [rbx]` (162 bytes). Tried int return instead of bool, copying the two ints into locals first.
