
## 2r-m14k (claude), 2026-12-22 12:10:31Z

Complete but for lea rcx, [rsp+0x30]: argument 0 of 0x140090F10, which the original leaves unset here (as in 0x14015A330 and 0x140092CC0); it needs that entry in the reviewed table. What fixed the rest: the arguments of 0x1407CB8B0 through a forceinline wrapper, and a control block of its own (destroy at +0x10, delete at +0x18) whose weak count is dropped as 'long n = _InterlockedExchangeAdd(&nWeak, -1); n -= 1; if (!n)'.
