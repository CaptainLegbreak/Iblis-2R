
## 2r-l8q4 (claude), 2026-12-16 20:02:42

Near miss: chained hash-table walk. First form (iterator holding the current bucket, SeekBucket(start)) is 150 of 152 bytes: the original tests the bucket count as 32-bit (test r10d) and precomputes i+1 in ecx during the bucket scan (lea ecx,[r8+1]), which suggests a next-bucket index with post-increment; that form alone came out at 108 bytes, so it needs the two combined.
