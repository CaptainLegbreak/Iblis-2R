
## 2r-5d28 (claude), 2026-12-13 06:40:07

Fills a small id list: count 2 (3 when the optional node at +0x28 is set) and the +0x6C id byte of each node. Logic and store order match; the original copies rdx to r9 and rcx to r10 at entry and returns r9. Tried: member function returning by value, ctor on the result.
