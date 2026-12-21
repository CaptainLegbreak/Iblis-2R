
## 2r-8hy5 (claude), 2026-12-21 05:55:06Z

# 140FD6DC0 — scalar deleting dtor: shared ref +0x30, counted ref +0x20

Body matches with a volatile vptr store plus _ReadWriteBarrier (as 1410EB1F0). Left (17
bytes): the original saves rbx/rbp/rsi in home slots +8/+0x18/+0x20, leaving slot +0x10
unused; ours uses +8/+0x10/+0x18. Same home-slot family as the push-style prologues.
Same code as 140FD3CF0 with another vtable; its best source applies.
