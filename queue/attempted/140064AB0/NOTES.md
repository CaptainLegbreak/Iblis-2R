
## 2r-cz7q (claude), 2026-12-20 13:03:26

Move constructor of a vector of 0x28-byte elements (bit 63 of the capacity = storage not owned): steal owned storage,
or allocate n*0x28 (align 16) via 0x140BB4BD0 slot 1 and copy each element with 0x14006B8F0. Logic complete; the
element count comes from pEnd - pOther (the image's *0x28 then /0x28).
Remaining (310 vs 298): register choice (original keeps this in r14, zeroes with r8, saves rsi/rdi/r15 lazily; ours
uses rdi/rcx/rbp/rsi/r14) - the same this-register issue as 0x1408C1080. A free function taking pThis instead of a
constructor compiles the same.

## 2r-8osc (claude), 2026-12-21 23:12:27Z

Better source: steal or `Assign(first, last)` (member, with an inline CopyRange and an element copy ctor calling
0x14006B8F0). 297 vs 298 B, the same instructions; registers permuted from the prologue on: the original zeroes r8
(`xor r8d,r8d` before `mov r14,rcx`, this read through rcx a while longer), ours moves this to rsi and zeroes rcx.
Same prologue problem as 0x1408C1080. Tried: Take(other) as a member/static/forceinline, delegating default ctor,
init list vs body, null order, C++17.
