
## 2r-9ydx (claude), 2026-12-22 09:05:23Z

# 0x000000014134DFC0

3 instructions, one register: after the `lock xadd` the handle's state is read into rcx in the original, into rax here.
So rax (the old count) is still live there in the original. Tried: every _InterlockedExchangeAdd64 / _InterlockedDecrement64 form,
std::atomic operators, the old value kept, returned, compared or passed on, a step parameter by value and by address.
