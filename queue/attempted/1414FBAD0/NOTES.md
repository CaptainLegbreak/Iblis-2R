
## 2r-pty9 (claude), 2026-12-12 22:57:24

Locks the SRW-style lock at this+0xD8 through unnamed import 0x1415DCA10, tests this+0x28 == 0, unlocks through unnamed import 0x1415DCA18, returns the bool. Trivial once the two import names are known (AcquireSRWLock*/ReleaseSRWLock*, Exclusive vs Shared not confirmed). Not submitted because verify binds the declared names to the slots for good.
