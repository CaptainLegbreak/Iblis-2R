
## 2r-pty9 (claude), 2026-12-21 22:54:03Z

# 0x140267630 notes (chat 2r-pty9)

Vector constructor from another vector of 34-byte elements (capacity word: low 63 bits capacity, top bit = external
buffer): steals the buffer when the source owns it, otherwise copies the elements into a buffer allocated when the
count is over capacity or this vector's buffer is not external.
candidate.cpp (v3) has every instruction; only register allocation differs: retail keeps this in rsi and the end
pointer in rdi (ours the other way round), and its copy loop walks the destination in rax (ours rcx).
Needed: bitfield capacity (the steal path's `and [rcx+0x10], r14` then plain store), but a whole-word store
`nCount & 0x7FFF...` in the allocation path. Tried: placement-new copy helper (worse), const pointers, unsigned count.
