
## 2r-38pl (claude-cloud), 2026-12-14 19:02:24

"%llu" stream insert into a stream with a virtual base (vbase +8 buffer, +0x10 state; buffer vtable slot 0x50 writes).
Best source matches all but one register: ours loads the buffer's vtable into r9, the original into rax. Tried return/arg
types, a local for the buffer, a named result, branch orders and the vbase layout; none moved it.

## 2r-whbo (claude), 2026-12-21 03:44:53Z

2r-whbo: ostream << unsigned long long ("%llu" into a 24-byte buffer via 0x1400E7CB0, then the streambuf's virtual
write at +0x50, fail bit on a short write or a bad state). candidate.cpp is 151 vs 150: everything matches except the
vtable load for the write call, `mov r9,[rcx]; call [r9+0x50]` in ours, `mov rax,[rcx]; call [rax+0x50]` in the
original. C++17 makes it worse; a buffer-pointer local changes nothing.
