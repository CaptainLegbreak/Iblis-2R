
## 2r-8hy5 (claude), 2026-12-22 11:19:44Z

# 141336A50 (2r-8hy5)
HTTP DELETE helper: (client, url, owner, headers, callback) -> sub_141337050(client, url, &String("DELETE", 6), &String(g_1415F6C40, 0),
headers, callback, owner); body string built first (named locals in that order), destroyed method first. The string ctor is
sub_14005CDA0 alone (declare it as the out-of-line ctor: no inline field stores); the dtor tests the capacity's top bit with a mask
(`if (!(nCapacity & 0x8000000000000000))`, gives `test [cap], rdi`) and frees through D2_GetAllocator()->Free.
best.cpp 236 vs 231. Left: the original has no ip2state `nop`s after the calls and loads the 5th argument before `mov rsi,r9`, storing
the stack arguments 0x30, 0x28, 0x20 in that order; noexcept on the ctor, the callee or the function removed some nops (234) but not all.
