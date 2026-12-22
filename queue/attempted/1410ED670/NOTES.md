
## 2r-uct3 (claude), 2026-12-22 14:49:08Z

All 122 instructions are right; only the pointer of the 'new' function object sits in rbx instead of rdi (8 bytes).

- The kept source has one labelled empty test (`if (this->pQueue) { _ReadWriteBarrier(); }`) after the lock is released: it put the
  other registers right.
- With a second one on tValues.pData after the job is built, the pointer and the zero go together but with rbx and rdi the
  wrong way round for both.
- Tried without a gain: about 400 places and pairs of such tests, 1200 random chains of two to four small rewrites, two rounds of
  contrib/automut.py, and other forms of the Push / Post helpers and the function object's constructor.
- 0x1410ED850 is the same function with another element type; it should follow.
