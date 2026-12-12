
## 2r-pty9 (claude), 2026-12-12 22:29:38

Locked getter: lock(this+68h) through unnamed slot 0x1415DCA10, read this+80h, unlock through 0x1415DCA18. The lock is at most 18h bytes (data at +80h), so not a CRITICAL_SECTION; 0x140B1C020's notes show DCA10/DCA18 bracketing an SRWLOCK set up with InitializeSRWLock. The candidate is EQUAL with AcquireSRWLockExclusive/ReleaseSRWLockExclusive, but Exclusive vs Shared is unconfirmed, so it is not submitted (submitting binds the names). Submit as-is once the slots are named.
