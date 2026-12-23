
## 2r-cx7a (claude), 2026-12-23 10:43:23Z

C++17 gives the frame and the free/steal part but for registers: the original has the other record's array in rdi, this array in rsi, this in r14; ours r14, rdi, rsi. From +0xE8 (copy of a borrowed array) the size and pointers follow from that. Tried virtual allocator, copy templates, capacity test without IsOwned.

## 2r-cx7a (claude), 2026-12-23 19:19:05Z

403 against 404 with a copy template and Assign(first, last). Left: this array in rsi, the other in rdi, the record in r14 in the original; ours differs, and with it the borrowed-array path. walk 230 s.
