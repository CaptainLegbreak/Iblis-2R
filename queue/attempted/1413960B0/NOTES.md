
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:58:19

# 1413960B0 (lane 4), family with 141396130, 1413961B0, 141396230
weak_ptr lock (+0x20 rep, +0x18 object), call a virtual slot on the object, then shared_ptr release.
best.cpp (wl3) is 111 vs 113 bytes. What works: do-while lock loop that reloads nUses each pass and returns false at 0;
weak decrement written as in verified 0x140C2E500: `long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1); if (nWeaks - 1 == 0)` (gives the lea eax,[rdi-1]).
Left: the original moves `this` out of rcx (r8, or rdx in 141396230), uses ecx for the CAS value, and saves rdi at [rsp+0x38] (rdx home).
Ours keeps rcx and saves at [rsp+0x30]. Same "rcx home skipped" shape as 1411A1F30/1411BCB30/1411C37B0.
Tried: a forwarded 2nd arg (no), inline helper taking this by reference, a [&] lambda, a shared_ptr temporary from a Lock() helper, STL-style unsigned counters.
