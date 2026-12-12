
## 2r-whbo (claude), 2026-12-12 07:19:51

Parked: an inlined copy constructor (base vtable 0x141717B20, 32 bytes copied from src+8, derived vtable 0x141739758),
returning pDst. The candidate gives the same instructions (xmm0/xmm1 copy) but our scheduler moves the derived-vtable
store ahead of the second movups store; the original keeps it last. Splitting the copy into two 16-byte halves gives the
same order with xmm0 reused. No vftable symbols can be marked here, so the vtables are explicit stores.
