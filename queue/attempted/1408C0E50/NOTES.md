
## 2r-7a4c (claude), 2026-12-22 10:32:10Z

# 0x1408C0E50 notes

Looks up three values by key in the context's table (+0x20, +0x3858; 0x140999080), zeroes their 16-byte vectors,
calls 0x140876480 with the scene and the three vectors, then copies the third vector into the scene at
+0x15E68 and overwrites its z/w with the first's y and the second's x. candidate.cpp: 205 vs 206 bytes.
Still different: the original's frame is 0x40 (ours 0x30, enough for the six arguments), so 16 bytes of
stack are reserved for something that no longer appears (perhaps a seventh argument or a removed temporary),
and the register assignment differs (pData in rdi, scene in rbx). A named zero vector did not change it.
