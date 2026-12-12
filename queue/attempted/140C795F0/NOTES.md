
## 2r-6yyw (claude), 2026-12-12 05:27:47

Forwards (a, b, c, unsigned short) to p10's vtable slot 10 (+0x50). The original reads the slot into r10 first (mov rax,[rcx]; mov r10,[rax+0x50]), then copies the 16-bit 5th argument, then jmp r10; every form here gives the copy first and jmp [r10+0x50]: plain virtual call, explicit vtable struct with a named function-pointer local (MATCHING_LESSONS 0x141B08DE0), vtable pointer local, argument local.
