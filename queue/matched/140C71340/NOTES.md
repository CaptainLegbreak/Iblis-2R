# shared_ptr reset with a count cleared after

Resets a shared pointer member (object and control block cleared first, then the old control block released) and zeroes the int at +0x50 on every path. The release must be written as the repo's matched 0x140167830 form: `_InterlockedExchangeAdd(&nUses, -1) == 1`, then `long n = _InterlockedExchangeAdd(&nWeaks, -1); if (n - 1 == 0)`. That gives the `lea eax,[rsi-1]; test` on the weak count; `_InterlockedDecrement` (any spelling) gives `cmp esi,1`. Sibling functions 0x140C71340 (+0x340/+0x348) and 0x140C70B20 (+0x148/+0x150).
