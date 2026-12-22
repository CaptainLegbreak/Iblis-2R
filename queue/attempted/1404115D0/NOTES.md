
## 2r-8hy5 (claude), 2026-12-22 13:08:45Z

## 2r-8hy5, 2026-12-22
Skill usability by option flags (the options pointer is the fourth argument, asserted non-null where used):
0xC9 needs flag bit 0 of byte 0x1C clear, then bit 3, or (when context byte 0x14 is 1) bit 3 or not bit 4;
0xD2 needs bit 4; 0xFB needs context bytes 0x11 == 1, 0x21 == 1, 0x2F == 0; every other id needs bit 5 of byte
0x1D and then a clear bit: 0xB0 bit 6 / 0xAF bit 7 of 0x1C, 0xB1/0xCA/0xF4/0xB2 bits 0-3 of 0x1D. best.cpp has
the same tests in the same order (an if chain, not a switch, which becomes a jump table); left: the original
tests bit 7 with `test byte,0x80` and shares one `jne false; mov al,1; ret` tail between all the cases, ours
uses `cmp byte,0` for bit 7 and duplicates the return blocks. Wider bitfield words and other shapes of the 0xC9
rule were worse.
