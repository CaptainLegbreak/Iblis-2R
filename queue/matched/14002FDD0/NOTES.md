Import slot 0x14154E540 named InitializeSRWLock. Evidence: it takes an 8-byte global (g_141D23630 and g_141D23638 are
8 apart); the atexit dtor 0x141522330 is an empty `ret 0`, so nothing has to be freed; the same globals are later passed
to slot 0x14154E9F8 and then 0x14154EA00 around a critical region (0x1400683EB / 0x140068422), which looks like the
Acquire/ReleaseSRWLockExclusive pair. InitializeConditionVariable is the other 8-byte candidate, but a lock/unlock pair
around code doesn't fit a condition variable.
