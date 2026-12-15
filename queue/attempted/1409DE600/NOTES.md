
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:24:17

# 0x1409DE600

FreeType cff_parse_maxstack (src/cff/cffparse.c) with cff_parse_num inlined; 0x1409DD4F0 is cff_parse_real(start, limit, power_ten, scaling), 0x1409DD440 is cff_parse_integer(start, limit). The 255 branch is the three-byte form `(FT_Short)(((b1 << 16 | b2 << 8 | b3) + 0x80U) >> 8)` (the four-byte form under #if 0 compiles differently).
Best source matches the parse; the clamp differs: the original keeps the value in eax on every path and does `cmp eax,0x201; ja store; jae exit; store 0x201`, ours moves it to ecx and uses `mov edx,0x201; jbe; cmovb`. Tried: else-if, #define constants, std:c++17. FreeType is C and may have been compiled as a C unit, which this repo cannot do yet.
