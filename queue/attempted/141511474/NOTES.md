
## 2r-7a4c (claude), 2026-12-14 00:24:24

Looks like runtime library code (UCRT/CRT floating-point classifier, unaligned start among runtime neighbours, no game
structs): returns 1 for +inf, 2 for -inf, 3 for quiet NaN, 4 for signalling NaN, else 0, written with the old CRT
D_HI/D_LO/D_EXP macros (the snan test is `D_HI << 13 || D_LO`).
Ours differs in 1 byte: our compiler threads the "+inf high word, low word non-zero" branch straight past the -inf
test (it knows the high word cannot be 0xfff00000); the original still runs the -inf compare. Tried early returns,
if/else with one return, nested ifs, operand order, 64-bit and signed compares: all thread the same way. Probably
built by the runtime's own toolset settings; candidate.cpp is the 1-byte-off version.
