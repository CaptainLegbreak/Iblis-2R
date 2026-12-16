
## 2r-m2f5 (claude), 2026-12-16 15:16:23

# 0x1403264B0

A string stream buffer's overflow(int c): EOF (-1) returns at once; otherwise the string at +0x38 (String_140035890:
data, size, capacity, 16-byte buffer) first takes the length written so far (pptr +0x28 - pbase +0x20) when that is
longer than its size, then gets c appended (reserve size+1 via 0x14005CEC0, store, terminate), and 0x140326BD0 is
called with (this, gptr+0x10 - eback+0x08, written + 1). Returns c.

candidate.cpp (members: String::SetSize / PushBack inline, StringBuf::Overflow) is 2 bytes off: only the register
naming of the `data[size] = c` store after the reserve call. The original loads size into rcx and data into rax
([rcx+rax]); ours loads size into rax and data into rcx. Everything else (rdi saved but unused, reloads, scheduling)
matches once the string ops are inline helpers (a flat body CSEs the size into rbx: 151 B).
Tried without effect on the swap: free inline helpers vs members, c++17, index/pointer spellings
(`*(p + n)`, `*(n + p)`, data or old size in a local first, pEnd pointer), a char_traits-style assign(char&, const char&),
char vs unsigned char vs int parameter for PushBack. Recomputing size+1 after the reserve changes the shape (143 B).
