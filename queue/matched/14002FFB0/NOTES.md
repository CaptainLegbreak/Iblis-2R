Import slot 0x1415DC548 named InitializeSRWLock. Evidence: it takes an 8-byte global (g_141E128B0 and g_141E128B8 are
8 apart); the atexit dtor 0x1415B0AB0 is an empty `ret 0`, so nothing has to be freed; the same globals are later passed
to slot 0x1415DCA10 and then 0x1415DCA18 around a critical region (0x1400683EB / 0x140068422), which looks like the
Acquire/ReleaseSRWLockExclusive pair. InitializeConditionVariable is the other 8-byte candidate, but a lock/unlock pair
around code doesn't fit a condition variable.
