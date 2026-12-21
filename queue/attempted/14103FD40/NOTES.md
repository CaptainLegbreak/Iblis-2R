
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:27:32Z

# 0x14103FD40 (lane 2, 2r-s48u, Dec 21)

Not attempted past a placeholder (time). SSE intrinsics: returns (through the hidden result pointer in rcx) the
sum of an array of floats (stream rdx: data +0, count +8). When +0xC (a stride) is non-zero it sums 12 floats per
step with three addps accumulators, handles the tail with masks loaded from the table at 0x1416D1CF0 indexed by
(end - p) & 0xF, then folds the accumulators with shufps 0x4E / 0xB1 adds. When +0xC is zero it returns
count * data[0]. Siblings with the same shape probably sit near 0x14103FC20 (which is matched).
