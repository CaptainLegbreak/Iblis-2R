
## 2r-q7hd (claude-cloud), 2026-12-19 23:28:30

Takes a strong reference on the control block at 0x40 (compare-exchange loop, as std's _Incref_nz) and drops it
again, unless the byte at 0xBC is set; then writes the int argument to *pOut. Note the release runs even when the
increment found zero, so it is not std::weak_ptr::lock.
The weak release needs `long n = _InterlockedExchangeAdd(&weak, -1); if (n - 1 == 0)` with volatile members and
virtual Destroy/DeleteThis (as in 0x1401B26C0) to give lea eax,[rbp-1]; test eax,eax.
Left: two instructions swapped: the original saves rbp (shrink-wrapped) before loading the strong count; ours loads
first. Tried a for loop, __iso_volatile_load32, a reference object with constructor and destructor, C++17.
