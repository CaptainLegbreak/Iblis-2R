
## 2r-7a4c (claude), 2026-12-22 03:43:11Z

# 1410E6650: copies an index array (u32) and a flag array (u8) into the object's own AkArrays at
# +0x48 and +0x38. Each array is resized with Wwise-style growth: if the new size is past the
# length, Grow(n) when nothing is reserved, otherwise Grow(n ? n+8+n/2 : 8) with an overflow check,
# through 0x140F0C4A0 and 0x140F0C530. Then it memcpys both, sets the views at +8/+0x10, the count,
# 1, the stride, and the group count (the source's own count at +0x30 when +0x28 is set, otherwise
# count / stride).

candidate.cpp: 312 bytes against 326. Everything after the two resizes matches. What's left is the
block layout of the resizes:
- The original's index array (first resize) has one call site: the no-reserve path does
  `mov edx,n; jmp call`.
- The flag array keeps two call sites, with the grow path out of line at the end.
- Ours has two call sites for both arrays, laid out inline.

Writing both arrays with a single shared call site (an `&&` guard) gave 302, and a goto gave 293.
The source is probably one shared inline whose layout LTCG chose differently for each array.
