
## 2r-5d28 (claude), 2026-12-19 23:47:49

# 140E4DFA0: refined reciprocal square root of |x| over a float array

Out, in, unsigned count. Sixteen at a time when both pointers are 16-byte aligned, then four at a time, then one at a time. The refinement is the same one as matched 0x140E51BF0 (rsqrt estimate, one Newton step, zero and infinity skip the correction).

What best.cpp gets right:
- Abs mask, infinity and one half are the extern const vectors at 0x1415E6BF0, 0x1415E6C70, 0x1415E6C60; 3.0 is a literal. In the 16-wide loop the original reads the three globals into locals at the top of each iteration (they reload after the stores), with 3.0 and zero hoisted.
- Vector order: mask = (0 != v) & (v != inf), then v*y*y, then y*half, result (3 - mask&vyy) * halfY.
- The scalar tail takes the absolute value with a shift left and right by 1, and compares against an infinity literal.

What is left: the original's four-wide loop is unrolled four times by the compiler (trip-count check, then a remainder loop), which accounts for most of the 931 against 588 bytes. Our compile keeps it rolled under every loop form tried (while, for, a precomputed last pointer, an input offset). This looks like a profile-driven unroll.
