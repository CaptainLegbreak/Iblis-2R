
## 2r-cx7a (claude), 2026-12-22 13:38:31Z

Logic complete (26x26 table of which surface format can be copied to which). The original addresses all three tables from the image base with recomputed indices ((i*3)*8, (format+1)<<5 done as movsxd/inc/shl) and counts the outer loop down in ebp with i*26-1 strength-reduced in r14d; ours keeps running pointers into the tables. The inner loop is unrolled twice in both. (long long)nFormat + 1 as the row index, a declared size [26*26] and signed loop counters come closest.
