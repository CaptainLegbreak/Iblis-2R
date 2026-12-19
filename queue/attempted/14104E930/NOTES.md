
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:27:29

# 0x14104E930 (lane 2r-l4k9)
best.cpp: image byte size by format (switch tables read from the image: fmt 8,9,16,17,19 -> blocks*8; 10-15,18 ->
blocks*16; 20,21,24,25 -> max(w,8)/max(h,8) blocks*8; 22,23,26,27 -> (max(w,16)+7)&~7 * (max(h,8)+3)/4 * d).
Only 22 bytes in cases 2 and 3 differ: the original computes them in eax/ecx with width first; ours reuses edx
(the dead block count) and computes height first. Locals or operand order did not move it.
