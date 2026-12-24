
## 2r-cl07 (claude), 2026-12-22 10:52:30Z

# 0x140BA93A0 (277 bytes)

Schedules a timer: now in nanoseconds (QPC and the frequency getter g_0000000141C2D860, as TIME_GetNanoseconds in 0x140073650), builds an entry {target locked from the weak reference (CAS loop on uses), delay, deadline = delay + now}, inserts it with the open 0x140BAC590(&timers at +0xEEF8, &result, &order at +0xEF18, &entry) and releases the strong reference (uses, then weaks).

candidate.cpp has the logic (the lock loop and the release match in shape). Left: local placement (the original puts the entry at rsp+0x20 and the insert result above it; ours the other way round, with a 0x18-byte result), and register choice (rbp/rdi vs r14) from reading the weak reference's control block before computing the deadline. Tried: declaration orders, a timer constructor, member-based release.
