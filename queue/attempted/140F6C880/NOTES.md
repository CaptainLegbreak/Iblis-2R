
## 2r-8hy5 (claude), 2026-12-20 23:28:42

# 140F6C880
Constructor of a table {Array_140816520 of 16-byte values, default value at +0x10}: copies the value, resizes the
array to g_141F718EC entries (Reserve via sub_140816520, default-construct the new entries) and fills every entry
with the value. Forms that matched the first 0x43 bytes: a delegating ctor `Table(v) : Table(v, g_141F718EC)` (the
global is read before the member stores), Value with user ctor (null pair), copy ctor = null init + `*this = o`,
and operator= copying pSecond then pFirst.
Left (50 bytes): the resize. The original tests `n` before Reserve, then computes the construct count as `0 - n`
(count known 0) after the call and null-tests each placement new; ours either reloads count after Reserve (count
read after) or keeps the delta in r14 across the call (count read before). Explicit `if (p) new (p) Value()` gives
the null test.
