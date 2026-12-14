
## 2r-8hy5 (claude), 2026-12-14 00:55:11

# 0x140B19B40: call under a global SRW lock (g_141E53618 + 0x178) with a lock guard passed by address

Shape: AcquireSRWLockExclusive, copy 16 bytes from *arg into a local, call sub_140B1A620(&copy, 0xFF, 5000, <r9
unset>, 1, <unset>, 0, &guard), ReleaseSRWLockExclusive, return the result. The function's unwind info carries a
termination handler (the guard's destructor under the original's EH), and args 4 and 6 are not set up (LTCG).
Our build has no /EH, and the repo has no __try/__finally precedent, so not attempted beyond reading.
