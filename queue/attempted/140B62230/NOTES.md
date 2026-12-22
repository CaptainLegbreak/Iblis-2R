
## 2r-7a4c (claude), 2026-12-22 06:56:43Z

# 0x140B62230 (under the SRW lock at +0x38: find the item for a 64-bit key, mark it finished, run its callback)

candidate.cpp has the image's blocks in order: murmur3 fmix64 of the key, bucket index `((h >> 33) ^ (u32)h) &
(n-1)` into u32 buckets (+0x78, count +0x98), 16-byte slots (+0x80) and next links (+0x88) with -1 as the end; the
index loop breaks out and the slot pointer is formed after it (gives the image's `shl rax,4; add; je`). Then
bFinished (+0x5C) = 1 and, with nothing pending at +0x48/+0x88, the callback (+0x18) is called with (+0x20, owner+8,
+0x00) after unlocking.
Left (296 vs 294): register choice. The image keeps `this` in rsi and the key in rbx, pushes rdi (unused) and saves
rbp/r14 in home slots on the callback path; ours keeps `this` in rbx, the key in rdi and pushes r14. Also the image
aligns the chain loop with a nop.
