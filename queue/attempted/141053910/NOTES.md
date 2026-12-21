
## 2r-cl07 (claude), 2026-12-21 04:21:18Z

# 0x141053910 (SIMD vertex transform, split body)

Only the first 192 bytes are this entry: it jumps on to 0x141053B8A, so the body is split
across chunks. Needs the whole routine (indexed table at 0x141D26A50 picks two matrix rows,
the source stride is count*size or 16) worked out first; not attempted here.
