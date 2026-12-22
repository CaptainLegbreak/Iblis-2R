
## 2r-cl07 (claude), 2026-12-22 10:45:40Z

# 0x1410CD850 (274 bytes)

Bounds of an array of 2D points (span: pointer, count): starts min/max at the first point, and when the data is 16-byte aligned runs an SSE loop over 4 points at a time (two min/max accumulators, folded with movhlps/shufps 0x55), then finishes the rest with scalar minss/maxss; builds the rectangle from (min, max) with the open 0x1410CEDE0 and returns it by value.

Not attempted: needs an exact SSE intrinsic sequence (unaligned-start check, paired accumulators, horizontal folds) and the result constructor is open.
