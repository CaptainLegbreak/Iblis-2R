
## 2r-q7hd (claude-cloud), 2026-12-20 00:22:10

# 0x1409A3010 notes (lane 2r-q7hd)

Returns an owning pointer (hidden return) to a new 0xB0-byte record from the default allocator: memset 0, then
+0x70 = -1, pointer pairs at 0x10, 0x30, 0x40, 0x50 and the word at 0x6C zeroed again, +0x74/+0x78/+0x80 = 1,
+0xA8 = 0xF. The repeated zero stores survive only when they come from member constructors (pair structs with a
user ctor) under value-initialisation (`new (p) Record()` with NSDMIs for the non-zero fields). candidate.cpp
gets all of them but the store to +0x10 (our compiler drops the first pair's first store; storing pSecond first
keeps both but in the wrong order), and the null path: the original has its own epilogue storing rax (null) to
the result, ours merges the paths (`mov rax,rdi` placement). Tried separate one-pointer members, ctor body vs
init list, NSDMIs inside the pair, an out-of-line inline ctor.
