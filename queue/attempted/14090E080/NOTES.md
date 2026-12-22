
## 2r-6yyw (claude), 2026-12-22 09:56:06Z

# 0x14090E080 (insert a copy of an element into the array of 0x14090DF80)

candidate.cpp has the whole logic: 0x14090E1C0 is a member returning a {first, last} pair through a hidden
pointer (rdx); equal ends mean build in place (the String copy ctor of 0x14090DF80), otherwise
`*first = Element(*pElement)` where String's copy-assign self-checks, frees owned storage, nulls the pointer and
calls 0x14090E390. Returns data + index.

Left: the original's frame is 0x10 bigger (the temporary Element sits at rsp+0x40, not 0x30), and it loads
first into rbx from the returned pair on the stack ([rsp+0x20]) before comparing; ours compares in memory.
Tried: plain struct pair (310 bytes), local copies of first/last (323), default-construct then assign (316),
structured binding (310), a pair with memberwise copy/assign (320, loads through rax and uses r14).
