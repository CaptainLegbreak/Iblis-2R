
## 2r-9ydx (claude), 2026-12-22 12:21:48Z

# 0x140B58480: opens a new temporary index file, "<directory>/index_group.<process>.<number>"

candidate.cpp is equal after the guard's PGO layout except for one swapped pair before the epoch offset is loaded:
the image has `mov rdi,[rsp+200h]; mov rsi,r9`, ours `mov rsi,r9; mov rdi,[rsp+200h]`. In ours the `_tls_index` load (folded
at link time) stands before them. Same case as 0x140650700 and 0x140650910 in docs/notes/claude.md: if tools/tlssched.py also took a
run that ends at the epoch offset, this function would be equal. About 300 spellings (parameter types, where the counter and the
process id are read, helper functions) gave only two orders, never the image's.
