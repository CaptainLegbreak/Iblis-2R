
## 2r-cx7a (claude), 2026-12-22 12:39:31Z

Whole logic written (model: verified 0x140C462C0 and 0x140C2F780's clock). 588 vs 569 bytes, instruction score 26. Left: the original keeps the store (for the semaphore) in rbp, the entry in rdi and its number in r12, ours spills the store to the stack; the second loop has registers of its own (rbx, rdi). The number has to be copied out of the lookup's result through a one-member struct, and a barrier keeps the time store before the count goes down. Tried: scope guard or plain semaphore calls, range helpers, C++17, asmclimb (5,000 rewrites).
