
## 2r-uct3 (claude), 2026-12-20 00:33:46

# 0x14133F590 weak pointer lock, else pass a request to the handler

Best source in candidate.cpp: 269 bytes against 271; everything matches except the very last weak-count
release of the locked control block. The original does `lock xadd [rbx+0xC], ebp; lea eax,[rbp-1];
test eax,eax; jne`; ours does `lock xadd [rbx+0xC], ebp; cmp ebp,1; jne`. The request temporary's release
earlier in the function matches in both. Needed for the rest: the CAS loop as do/while that rereads the use
count each time, and the handler pointer in a local so the vtable load is hoisted.
Tried for the weak release: _InterlockedDecrement == 0, !_InterlockedDecrement, ExchangeAdd(-1) == 1,
ExchangeAdd(-1) - 1 == 0, <= 0, a separate DecrementWeak helper. None changed it.
