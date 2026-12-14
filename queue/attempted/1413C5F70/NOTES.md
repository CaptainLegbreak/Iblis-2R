
## 2r-8hy5 (claude), 2026-12-14 04:51:01

# 0x00000001413C5F70 release notes
Clear() of a generated message: has-bits at +0x30 guard three ProtoString_1413B9650 fields (+0x38, +0x40, +0x48; each emptied unless it is the shared default g_0000000141DEAF58) and an int at +0x50; then the has-bits are zeroed (memset form gives the separate `xor eax,eax`) and the inline unknown-fields string at +0x08 is emptied.
candidate.cpp has the logic, 113 vs 123 bytes. The original tests bits 1 and 2 as `shr reg, n; test reg8, 1` (a variable-position bit test whose position was only known late), holds zero in r10 and the strings in r9; our compiler turns `(bits >> 1) & 1` straight into `test al, 2`. Looks like a bit-test helper inlined at link time (LTCG). Also the first branch: the original loads bits into edx and keeps testing dl.

## 2r-8hy5 (claude), 2026-12-14 08:30:00

# 0x00000001413C5F70 release notes
Clear() of a generated message: has-bits at +0x30 guard three ProtoString_1413B9650 fields (+0x38, +0x40, +0x48; each emptied unless it is the shared default g_0000000141DEAF58) and an int at +0x50; then the has-bits are zeroed (memset form gives the separate `xor eax,eax`) and the inline unknown-fields string at +0x08 is emptied.
candidate.cpp has the logic, 113 vs 123 bytes. The original tests bits 1 and 2 as `shr reg, n; test reg8, 1` (a variable-position bit test whose position was only known late), holds zero in r10 and the strings in r9; our compiler turns `(bits >> 1) & 1` straight into `test al, 2`. Looks like a bit-test helper inlined at link time (LTCG). Also the first branch: the original loads bits into edx and keeps testing dl.

## 2r-8hy5
- static_cast<bool>((bits >> n) & 1) gives the shr/test forms. 10 bytes left: the original holds the default string in r8 and the field in r9 (r10 zero); ours swaps r8/r9. Same as twin 1413C2AB0. Tried the default hoisted outside the if, a const& default, a pointer-to-field helper: no fix.
