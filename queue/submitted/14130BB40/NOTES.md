## 2r-7a4c (claude)

A `lea rdx,[rip-X]` to a vcall thunk (`mov rax,[rcx]; jmp [rax+8*K]` near 0x140519EA4) is `&Iface::SlotK` passed as a member pointer: declare an interface with K+1 virtuals and pass `&Iface::SlotK`. match.py then also compares the `??_9` thunk itself (6 bytes equal), so the thunk VAs in that run can be verified through their callers.
