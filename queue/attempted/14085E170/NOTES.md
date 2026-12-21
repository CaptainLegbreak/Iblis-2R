
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:42:46Z

# 0x14085E170 (lane 2, 2r-s48u, Dec 21)

Destructor of an object with: an element array at 0x00 (0x20-byte elements destroyed by 0x14053CBF0, storage freed
when capacity >= 0), six shared pointers at 0xE0 destroyed in reverse through 0x1401AE0F0, one shared pointer at
0x140 released inline (weak test written `n - 1 == 0`), a map at 0x150 (0x14088AA40) and a table at 0x170
(0x14088A990). Members in that order with their own destructors give the right code and the right instruction
sequence.

Still 15 bytes off: the original computes the slot-array end (this+0x140) into rdi before the inline release and
uses rbp for the -1, saving rdi in a home slot before the first call; ours computes the end after the release and
uses rdi for the -1. Also the pData free reads pData into a local first (done). candidate.cpp is the closest
version. An explicit-body version (manual calls) was worse.
