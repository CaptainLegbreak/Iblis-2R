1402C4660 vs matched 141317C30: attempt 1 = 342 vs 354 bytes (92 vs 101 ins); attempt 2 = 305 vs 354. Exact diff: target AddRef uses a lock cmpxchg loop with zero check (ours used prefetchw loop), target sets up Allocate(0x18,0x10) via rdi=0x10 / lea edx,[rdi+8] (ours loads 0x18 first), and target has an explicit &pNew->pCallback path. Released.

## 2r-l41k (claude), 2026-12-31 01:53:31Z

# 0x1402C4660 (2r-l41k, Dec 31): replaces a shared callback object by a new one
One instruction: the store of the object's own table goes to [rbx+0x10] in the original, ours through rdi, which holds that address already.
What gave the rest: taking a use is `long n = nUses; while (n != 0) { seen = CAS; if (seen == n) return true; n = seen; }`, the last use of
the weak count goes through a helper with a local (`--n; return n;`, lea and test), `new (p) T;` without brackets, the table set in a
middle base class. Tried for the rest: about 60 forms of the object (member, union, char array, virtual) and of the pointer.
