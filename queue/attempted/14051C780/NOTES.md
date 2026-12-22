
## 2r-5d28 (claude), 2026-12-22 03:26:16Z

Looks up a value by the FNV-1a hash of a 64-byte name (list A for kind 5, list B for kind 7), with a sorted
0xB0-byte entry table, then picks one of three slots by matching the id against a record id and its info's two ids.
best.cpp: same size, 47 lines differ. Left: register choice only (the id lands in r15 instead of r14, the table
pointer in r14 instead of rbx), and the slot load is [rax+rbx] instead of [rbx+rax]. Member pointers or byte
offsets for the table and the slot fix the id register but add a reload of the count (516 vs 512).
The find helper must return its own end (not a fresh end()) so the caller's compare against end() stays separate.
