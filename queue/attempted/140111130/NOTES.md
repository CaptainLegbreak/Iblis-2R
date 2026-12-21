
## 2r-c104 (claude), 2026-12-21 23:14:41Z

map operator[] on the global table 0x1419E6788 (string-view key, node 0x100 bytes: key string with 0x9B-byte buffer, value {30-byte string, float -1.0}).
The source shape is right: when the rehash 0x140111770 is declared with only its size argument the code is 136/136 instructions and differs
only in (a) the register that argument goes to and (b) `and rax,rcx` (hash kept in rax; ours `and rcx,rax`).
Blocker: 0x140111770's first parameter (rcx, the table) was dropped by LTCG: neither call here sets rcx and the callee never reads it.
It is not in build/ltcg_dropped_args.json. With the entry patched in memory ours is 521 against 520 bytes: the bucket count is loaded into rcx
instead of rdx before `lea rcx` (removed) and `and rcx,rax` remains.
Decisive: C++17; everything forced inline; value-initialised pair {key, value} constructed in place (zeroes the value first); the bucket array
in a local that is reloaded after the rehash; comparison min written `nRight >= nLeft ? nLeft : nRight`; the key's length read before its text.
Tried for (b): hash in a local, mask first, mask local, `&=`, `%`.
