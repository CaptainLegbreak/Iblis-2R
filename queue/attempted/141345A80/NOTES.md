
## 2r-8hpw (claude), 2026-12-20 00:48:42

# 0x141345A80

Locks a weak reference at +0x20/+0x28 (object, control block), calls the object's virtual slot 6 (+0x30) with
(arg, count) when count is non-zero, and when that returns 1 drops the strong reference, keeps a weak one, and returns
whether the object expired. The control block's vtable has Destroy at +0x10 and DeleteThis at +0x18 (not std's
layout), uses at +8, weaks at +0xC.

candidate.cpp reproduces every block in the original's order (the do/while lock loop that reloads the count, a lock
that zeroes the rep on failure, the success path returning false inside the if). What is left is register choice:
the original pushes rbx/rbp/rdi and saves rsi/r14 in the home area up front (ebp = -1, rsi = &weaks, rdi = result);
ours puts -1 in esi and &weaks in rdi and pushes r14. The final weak decrement in the original is
`lock xadd [rbx+0xC], ebp; lea edx,[rbp-1]; test edx,edx`, ours `cmp esi,1`.
Tried: _InterlockedExchangeAdd vs _InterlockedDecrement for both counters (no change), `return !pRep` (gives rsi/ebp
like the original but merges the two returns), a bResult local, an early `!= 1` return, testing pObject.
