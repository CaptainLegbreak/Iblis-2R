
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:08:04

shared_ptr release (uses +8, weaks +0xC) of the member at this+8 (+0x110), then sub_140066270(member).
Ours is 99 vs 101 B: the original keeps -1 in esi and the member in rdi, and tests the weak count as `lea eax,[rsi-1]; test eax,eax`.
Tried: _InterlockedDecrement, ExchangeAdd(-1)-1, ==1, a local, STL-style Decref/Decwref helpers, a SharedPtr member destructor.
Same open shape as MATCHING_LESSONS line 880 (0x14034BA80): hand-written interlocked helpers get the body but not the registers.
