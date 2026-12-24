
## 2r-l37k (claude), 2026-12-24 08:27:04Z

# 0x140B23280 directory record constructor: near miss (2r-l37k)

candidate.cpp: derived from the file record of 0x140B23CA0 (still open, declared; its view argument by value, with a
hand-written copy constructor so the copy goes through rax as in the image), the derived vtable 0x141776A20 stored
between the base and the pool member (a comma expression in the pool's initialiser), a block pool at +0x88 (fields as
0x140615710's pool: allocator, 0x148, 0x40, 8, two self-linked list heads, memset of the slots, state 1, SRW lock),
then the lock taken, 0x140BC7EF0(pool, 0x40), released (an inline pool member, so the code is pool-relative), and a
slash appended when the path is not empty and does not end in one.

Left: the image spills the pool's address to the rdx home slot right after computing it (`lea rdi,[r14+0x88];
mov [rsp+0x68],rdi`), which changes its prologue (rbx saved in the home area, rsi/rdi pushed); ours spills nothing and
its unwind funclet computes this+0x88. Then the push_back's registers (image keeps the size in rbx from the char test).
Tried: list heads with constructors and destructors, the pool's allocator in its initialiser, placement new into a
union member, the pool as a second base class, the reserve inside the pool constructor.
