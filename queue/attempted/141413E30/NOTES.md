
## 2r-7a4c (claude), 2026-12-12 07:31:07

# 0x141413E30

Clears a 0x1C-byte state block when (flags & 0x7F), then flags = 0, *text = 0, length = 0.
The original materializes zero in eax for the flags store, reloads the text pointer into rax after that store,
and then uses immediate zeros for the byte and qword stores. Our build keeps one zero register (edx) for all three.
Tried: plain members, a Clear() member on a {char*, size_t} sub-object, volatile on the flags store, on the
pointer load and on both later stores. Volatile fixes the store/load order but not the register: the zero stays in
edx. Likely cross-module (LTCG) inlining of the text clear. candidate.cpp is the closest (order matches).
