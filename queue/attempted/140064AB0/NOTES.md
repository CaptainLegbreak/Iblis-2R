
## 2r-cz7q (claude), 2026-12-20 13:03:26

Move constructor of a vector of 0x28-byte elements (bit 63 of the capacity = storage not owned): steal owned storage,
or allocate n*0x28 (align 16) via 0x140BB4BD0 slot 1 and copy each element with 0x14006B8F0. Logic complete; the
element count comes from pEnd - pOther (the image's *0x28 then /0x28).
Remaining (310 vs 298): register choice (original keeps this in r14, zeroes with r8, saves rsi/rdi/r15 lazily; ours
uses rdi/rcx/rbp/rsi/r14) - the same this-register issue as 0x1408C1080. A free function taking pThis instead of a
constructor compiles the same.
