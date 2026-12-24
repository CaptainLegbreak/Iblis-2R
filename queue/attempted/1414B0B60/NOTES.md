
## 2r-uct3 (claude), 2026-12-19 21:12:36

Converts a 16-bit packed BCD value to binary, clamping each digit above 9 to 9.
Writing the value as four 4-bit bitfields reproduces the original's in-place digit tests ((v & 0xf0) > 0x90 and so on, with the ones digit as a byte compare). The remaining difference is code shape: the original uses a branch and a jump per digit with 9 kept in edx and no saved registers, while ours turns three digits into cmov with 9 in rbx (157 bytes against 158). Ternary, if/else, int and byte digit types made no difference.
