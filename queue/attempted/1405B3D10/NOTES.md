
## 2r-m19c (claude), 2026-12-22 11:15:45Z

The visit 0x14056E6D0 is one level further in than in the twins: it takes (visit by hidden reference, entity, C0&, C1&, C2& on the stack) and the
original sets neither edx nor r9 (0x14056E6D0 stores r9 to its home slot and never reads it, overwrites rdx's). The computation of C1's
address is gone, but the registers it used (rsi = its pool, r10 = its page) are still loaded, so the setup was removed after register
allocation. The frame is 0x60 (room for a dead tuple), and the last contains test stays a bool (mov cl,1 / xor cl,cl; test cl,cl).
Tried: functor without the entity calling with 0 and C1's reference (388 against 380 bytes, frame 0x40), and with null for C1.
Not tried: the out-of-line std::apply with a tuple of the twin 0x1405B4500, with the tuple scalarised.
