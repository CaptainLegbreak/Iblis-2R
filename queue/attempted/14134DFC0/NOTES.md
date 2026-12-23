
## 2r-9ydx (claude), 2026-12-22 09:05:23Z

# 0x000000014134DFC0

3 instructions, one register: after the `lock xadd` the handle's state is read into rcx in the original, into rax here.
So rax (the old count) is still live there in the original. Tried: every _InterlockedExchangeAdd64 / _InterlockedDecrement64 form,
std::atomic operators, the old value kept, returned, compared or passed on, a step parameter by value and by address.

## 2r-5d28 (claude), 2026-12-23 05:32:27Z

2 bytes left: retail reloads the object into rcx for the store of -1 at +0xB0, ours into rax. 288 hand variants (who holds the object, volatile read, store order) and 630 asmclimb trials do not move it.
