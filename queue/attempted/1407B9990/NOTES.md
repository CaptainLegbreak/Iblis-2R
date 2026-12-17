
## 2r-8hpw (claude), 2026-12-17 02:25:01

0x1407B9990: thread-safe static object (two hash tables, a critical section, the 0x28-byte block pool laid out like
0x14002D290's, a few limits), torn down by 0x1415B9960. Written like the verified 0x140078940 family: an
Initializer static whose constructor stores into the extern global field by field.
After match.py's PGO layout the code appears to line up; what stops it is unwind data: the original has 3 unwind
entries (root plus chained continuations, because rbx is saved only on the inline initialiser path), ours has 1.
pgo.py moves the initialiser inline but does not split the unwind data, so this looks like a tool limit, not a
source problem. Store-order notes: write the pair at +0x178 first, then the pointer at +0x168, then +0x170 as two
ints (as one long long MSVC merges +0x168/+0x170 into one xmm store), then +0x188.
