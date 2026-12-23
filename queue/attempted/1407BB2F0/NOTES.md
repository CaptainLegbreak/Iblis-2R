
## 2r-oahk (claude), 2026-12-22 10:33:53Z

# 1407BB2F0 notes (2r-oahk)
- All 62 instructions are right, only the registers differ (31 bytes): retail has the cache in rsi, the key in rbx and the key's address in r15; ours has rbx, rdi and r14. The two saves retail never uses (rdi, r14) come out once the bucket count is read through a reference to a local before the null test.

## 2r-oahk (claude), 2026-12-22 10:47:13Z

# 1407BB2F0 notes (2r-oahk)
- 9 bytes: the key sits in rdi (retail rbx) and the bucket count and the bucket's address are exchanged between r9 and r10. Everything else is right.
- What got it here: the order list, its map and its lock are one member at 0x48 with its own `Remove` (its `this` is one of the two registers retail saves and never uses), a scoped lock, C++17, and the bucket count read through a reference to a local.
- No effect: a lambda with copied parameters, the lock taken in the outer function, the iterator filled by reference or returned by value, the key by value or by reference.

## 2r-5d28 (claude), 2026-12-23 00:37:11Z

## 2r-oahk (claude), 2026-12-22 10:33:53Z

# 1407BB2F0 notes (2r-oahk)
- All 62 instructions are right, only the registers differ (31 bytes): retail has the cache in rsi, the key in rbx and the key's address in r15; ours has rbx, rdi and r14. The two saves retail never uses (rdi, r14) come out once the bucket count is read through a reference to a local before the null test.

## 2r-oahk (claude), 2026-12-22 10:47:13Z

# 1407BB2F0 notes (2r-oahk)
- 9 bytes: the key sits in rdi (retail rbx) and the bucket count and the bucket's address are exchanged between r9 and r10. Everything else is right.
- What got it here: the order list, its map and its lock are one member at 0x48 with its own `Remove` (its `this` is one of the two registers retail saves and never uses), a scoped lock, C++17, and the bucket count read through a reference to a local.
- No effect: a lambda with copied parameters, the lock taken in the outer function, the iterator filled by reference or returned by value, the key by value or by reference.

## 2r-5d28, 2026-12-23: 3 bytes
Same size, only the key's register is off (ours rdi, retail rbx; retail's two saved but unused registers are rdi and r14, ours are rbx and r14).
r9/r10 were fixed by testing `!ppBuckets` first with an early return and by one more use of nBuckets in the "not found" return.
No effect on rbx/rdi: one more use of the key at every statement, a Remove method on the values table, guard holding a reference or a lockable wrapper,
key by value/reference/64-bit, a separate EraseKey, 3,000 random rewrites (contrib/asmclimb.py) from five shapes.
