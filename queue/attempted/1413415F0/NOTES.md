
## 2r-8hy5 (claude), 2026-12-22 10:15:43Z

# 0x1413415F0 (lock-free queue constructor: node pool of 0x30-byte blocks, head and tail on one empty node)

candidate.cpp: pool built by 0x140C0BEC0(&pool at 0x20, argument, 0x30), a node placed in 0x140C0BF80's block (its
fields 0x10..0x28 cleared when the block is non-null), then three 16-byte atomic stores as
`Link expected = *p; while (!_InterlockedCompareExchange128(p, tag, ptr, &expected)) {}`: the node's link {0,0}, tail
{node,0}, head {node,0}. Every instruction matches; 18 bytes differ, all frame layout: the original's frame is 0x60 with
the three expected copies at [rsp+30h/40h/50h], ours 0x50 with them at 20h/30h/40h (one 16-byte slot more in the
original). The Link type must not be align(16) (that gives movaps/movdqa where the original has movups).
Tried: a desired-value local, the link passed by value, assignment instead of init, a member-wise init (212).
