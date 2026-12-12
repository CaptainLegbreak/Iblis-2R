
## 2r-c9q2 (claude), 2026-12-12 07:03:15

Logic is settled: n = 0; if (low byte of [+0x30]) { n = (bit0)*2; if (bit1) n += 2; } [+0x34] = n + [+0x10].
The original keeps the flags in edx and n in eax (`xor eax,eax ... add eax,[rcx+0x10]; mov [rcx+0x34],eax`) and tests
bit 1 with `shr edx,1; test dl,1`. Every variant tried (locals, >>= then &1, ternary, &2, inline helper, bitfields,
returning the sum) allocates the opposite way (flags in eax, n in edx) or adds n10 into a fresh register. Next idea:
a real bitfield struct of bytes at +0x30 (e.g. unsigned char bA:1, bB:1 in a byte with other bytes after), or a
switch on the two bits.
