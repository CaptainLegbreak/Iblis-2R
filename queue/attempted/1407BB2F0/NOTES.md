
## 2r-oahk (claude), 2026-12-22 10:33:53Z

# 1407BB2F0 notes (2r-oahk)
- All 62 instructions are right, only the registers differ (31 bytes): retail has the cache in rsi, the key in rbx and the key's address in r15; ours has rbx, rdi and r14. The two saves retail never uses (rdi, r14) come out once the bucket count is read through a reference to a local before the null test.
