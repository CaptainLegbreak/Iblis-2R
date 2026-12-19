
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:52:01

# 0x1415043A0 (lane 2, 2r-s48u)

Worker::Stop(): under the SRW lock at +0x30, moves the thread shared pointer (+0x20/+0x28) out, and if there was one
clears the running flag (+0x38), waits for the thread handle (INFINITE), closes it and nulls it. The moved-out
pointer is released (uses == 1 -> slot 2, weaks with the `n - 1 == 0` shape -> slot 3) before the lock is released.
Returns whether a thread was stopped.

std::shared_ptr's control block does not fit (its virtual slots are 0/1 here, the original uses 2/3), so
candidate.cpp uses the project's own RefCount shape (as in 0x14006BF60).

Best is 190 vs 188 bytes (early `return false` form). The original keeps this in rdi, the lock in rbp, the thread in
rsi and the control block in rbx, and builds the bool result in sil from the thread register (it is 0 on the null
path, `mov sil, 1` on the other). It stores immediate zeros. Ours puts the thread in r14 (push r14) and keeps a zero
register. Tried: bool flag, return-in-if, bool of the pointer at the end, explicit Acquire/Release with a scoped
local, a lock guard. None gives the original's register choice.
