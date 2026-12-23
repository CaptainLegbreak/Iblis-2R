
## 2r-c104 (claude), 2026-12-23 00:06:10Z

Everything is equal except the frame: the original has 8 more bytes under the callback (callback at +0x38, cookie at +0x60, frame 0x70; ours +0x30, +0x58, 0x60).
0x1413AA030 reads five arguments only. The sibling at 0x1413AB280 (opcode 9, 8 bytes of data) has its payload in that place, so an unused 8-byte local is likely.
Shape: the weak lock is `do { if (!n) return false; } while (!compare_exchange_weak(n, n + 1))` on a std::atomic (a plain while loop is rotated); the owner is copied
into a bound object, which is moved into the callback. Tried for the 8 bytes: a lock guard holding the owner by pointer or reference, byte and word buffers with one store.
