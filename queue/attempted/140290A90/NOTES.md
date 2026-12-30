
## 2r-l41k (claude), 2026-12-30 05:41:48Z

# 0x140290A90

Debug pair AF5BB0. All of the function is right (653 bytes, 187 instructions) but the clamp in the inlined setter of the missile's total frames (field 0x10,
kept between -0x8000 and 0x7FFF). Two half answers: the clamp as a macro that evaluates its value twice, with the frames by `const int&`, gives every register
outside it (16 instructions off); `int nHigh = 0x7FFF; if (nR < nHigh) nHigh = nR;` gives the original's 32-bit `cmovl r14d, eax` but moves the unit type to
another register (20 off). The original copies the frames to r9d at the setter's entry, compares ecx and moves r9d. About 500 spellings of the clamp, the
setter's parameter and the `Max(1, n)` before it didn't join the two; one empty loop at every place didn't either.
