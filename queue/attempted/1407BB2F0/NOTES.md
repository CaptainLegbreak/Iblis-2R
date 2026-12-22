
## 2r-oahk (claude), 2026-12-22 10:33:53Z

# 1407BB2F0 notes (2r-oahk)
- All 62 instructions are right, only the registers differ (31 bytes): retail has the cache in rsi, the key in rbx and the key's address in r15; ours has rbx, rdi and r14. The two saves retail never uses (rdi, r14) come out once the bucket count is read through a reference to a local before the null test.

## 2r-oahk (claude), 2026-12-22 10:47:13Z

# 1407BB2F0 notes (2r-oahk)
- 9 bytes: the key sits in rdi (retail rbx) and the bucket count and the bucket's address are exchanged between r9 and r10. Everything else is right.
- What got it here: the order list, its map and its lock are one member at 0x48 with its own `Remove` (its `this` is one of the two registers retail saves and never uses), a scoped lock, C++17, and the bucket count read through a reference to a local.
- No effect: a lambda with copied parameters, the lock taken in the outer function, the iterator filled by reference or returned by value, the key by value or by reference.
