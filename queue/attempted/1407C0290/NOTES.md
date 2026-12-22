
## 2r-cl07 (claude), 2026-12-22 09:43:54Z

# 0x1407C0290
Stops the worker thread: when running (0x141EF87C4), calls 0x1407D04B0, sets the stop flag, waits for and closes
the thread handle 0x141EFA9F8 (then nulls it), and under the SRW lock 0x141E2A1B0 replaces the job deque at
0x141E2A190 with an empty one (move-assign: Tidy 0x1407D17B0 on the old, a 32-byte copy, Tidy on the temporary)
and zeroes the count 0x141EF9B1C; finally clears the running flag.
candidate.cpp is 185 vs 186: one instruction left. The image zeroes the temporary with `xorps xmm0; xorps xmm1;
movdqu [rsp+0x20], xmm0; movdqu [rsp+0x30], xmm1`; value-init or memset gives one xmm0 stored twice (181), and the
intrinsic form here gives the two registers but stores the second with movups. A deque default constructor that
zeroes its two 16-byte halves separately (as in MSVC's _Container_base/compressed pair) is the likely source.
