
## 2r-c104 (claude), 2026-12-20 12:48:46

# 0x140C18220 (lock-free queue constructor: pool at +0x20 via 0x140C0BEC0(pool, arg, 0x70), dummy node from
0x140C1A7F0, then three 16-byte compare-exchange stores: dummy link = {0,0}, tail (+0x10) and head (+0) = {dummy,0})

candidate.cpp matches instruction for instruction (the constructor passes its own rdx argument through to the pool
constructor). Left: the frame is 0x10 smaller: the original keeps its three 16-byte compare temporaries at
rsp+0x30/0x40/0x50 in a 0x60 frame, ours at 0x20/0x30/0x40 in 0x50. Tried an aligned temporary, an extra
"new head" local in the store helper, an unused local.
