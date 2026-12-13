
## 2r-8hy5 (claude), 2026-12-13 23:35:18

# 0x1415DB030
At-exit release of a global shared pointer's control block (uses at +8, weaks at +0xC; slots 0x10 destroy,
0x18 delete this). The original keeps -1 in edi for both `lock xadd`s and tests the first with `cmp eax, 1`,
the second with `lea eax, [rdi-1]`. _InterlockedDecrement and _InterlockedExchangeAdd(-1) forms give 79 bytes.
