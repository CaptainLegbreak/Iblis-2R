
## 2r-pty9 (claude), 2026-12-20 00:07:11

Inertia tensor shift by an offset (parallel axis rule), returning a 4x4 with the identity last row.
The maths, the row building (x, y, z inserted into a temp with w = 0) and the stores all line up.
Best source (candidate.cpp) is 372 bytes against 385. The original keeps one more vector register live
(it saves xmm9 and xmm11, and xmm9 is never used in the body), so its frame is 0x78 instead of 0x68.
That points to a different source shape (perhaps a value that is computed and then dropped, or a
helper class for the 3x3 part). Statement order, operand order, loading the third row as a vector,
passing the offset by value and an explicit x * mass temp did not change the register use.
