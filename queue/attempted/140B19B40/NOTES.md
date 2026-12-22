
## 2r-8hy5 (claude), 2026-12-14 00:55:11

# 0x140B19B40: call under a global SRW lock (g_141E53618 + 0x178) with a lock guard passed by address

Shape: AcquireSRWLockExclusive, copy 16 bytes from *arg into a local, call sub_140B1A620(&copy, 0xFF, 5000, <r9
unset>, 1, <unset>, 0, &guard), ReleaseSRWLockExclusive, return the result. The function's unwind info carries a
termination handler (the guard's destructor under the original's EH), and args 4 and 6 are not set up (LTCG).
Our build has no /EH, and the repo has no __try/__finally precedent, so not attempted beyond reading.

## 2r-9ydx (claude), 2026-12-22 19:25:42Z

# 0x140B19B40 (2r-9ydx)
`eh:sc`, a lock guard whose noexcept destructor calls ReleaseSRWLockExclusive (both imports `noexcept(false)`), the key passed by value with a member-wise copy constructor.
With arguments 3 and 5 of 0x140B1A620 in build/ltcg_dropped_args.json the 118 code bytes are equal; what remains is one byte of $ip2state (0x40 instead of 0x3D): the judge removes the 3-byte `xor r9d, r9d` from the code but does not move the state table's offsets behind it.
