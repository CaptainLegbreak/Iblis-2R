
## 2r-lym7 (claude), 2026-12-13 00:14:35

# 0x14159D1F8
Parses a wide hex string into an unsigned int. The original is 8-byte aligned, keeps a dead zero in r10, and leaves the loop unrotated (jmp to the test at the bottom), which looks like separately built library code. Our compiles rotate the loop with a top guard and alignment nop; tried for/while/index forms and a delta variable.
