
## 2r-38pl (claude-cloud), 2026-12-14 16:22:11

Constructor of a three-level class with two vptrs (0x00, 0x18): each level's vtable pair is stored in turn (0x14171B3F0/0x1417320E0, then 0x1417AFCB8/0x1417AE598, then the leaf's own and 0x1417AE598 again), with the members between.
Written as plain stores, MSVC removes the overwritten vtable stores (dead-store elimination); marking the vptrs volatile keeps them but reorders the member stores and changes the zero register. Real vptr stores need the classes declared with their virtuals and every vtable entry defined in the unit (MATCHING_LESSONS line ~625); the vtables' sizes are not known yet.
