
## 2r-uct3 (claude), 2026-12-12 21:48:11

Code bytes are EQUAL with the candidate (guard constructor: AcquireSRWLockExclusive(&sub_140B1EF60()->lock at +0x1400), then this->p0 = &g_141D33090); only the unwind info differs because the original has a __CxxFrameHandler4 handler (the class has a member or base with a destructor), which the project flags cannot produce.

Import slot evidence: 0x1415DCA10 and 0x1415DCA18 are a pair (0x140B1C050, the matching destructor, calls DCA18 on the same +0x1400 lock; 0x140B1C070 brackets a list search with DCA10/DCA18 on global 0x141E53750). That global is set up at startup by 0x140045740 through slot 0x1415DC548 (the slot 0x14002ECB0 calls InitializeSRWLock) with an empty atexit destructor (0x1415BE160 is a bare ret), so it is an SRWLOCK, not a CRITICAL_SECTION. DCA10 = AcquireSRWLock*, DCA18 = ReleaseSRWLock*; Exclusive is the likely pair (1,451 and 1,609 call sites), Shared not ruled out.
