
## 2r-cl07 (claude), 2026-12-22 05:16:50Z

# 0x14104EEF0 notes (2r-cl07, Dec 22)

A render target's size setup, read from the disassembly:
- clear +0x70/+0x78, call virtual +0x28 (release), drop the shared ref at +8 (0x14061D0E0 with null);
- reset the texture, size (default from g_142621E20), format and log2 byte, then store the new texture (+0x10), size (+0x48) and format (+0x50);
- fill the 16-byte aligned float4 {w, h, w, h} and its reciprocal (ones from g_141824F20) inside the raw buffer at +0x18;
- store log2 of the width at +0x47 (0xFF when the width is not a power of two);
- call virtual +0x20 (create), return false if it fails, else set +0x58 = (log2 width <= 16 && height is a power of two) and return true.

candidate.cpp is 249 bytes against 249, with every operation in place. Two things are left:
- Registers: the original zeroes with r15 and saves an unused rbp (push rdi/r14/r15, three home slots). Ours zeroes with rbp (push r14, four home slots), which moves everything after the prologue by one byte.
- log2: the original does bsr in place, then setne al, movzx edx, al, neg dl, and dl, cl. Ours does setne cl, neg cl, and cl, al.
Tried several masking forms of the log2 helper, and computing the reciprocal before the stores (that part now matches).

Next idea: the unused rbp suggests an extra value at register-allocation time. Try the log2 helper returning int, or a different bool/int form for the found flag.
