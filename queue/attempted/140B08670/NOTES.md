
## 2r-7a4c (claude), 2026-12-13 06:51:54

# 0x140B08670

Frees two global handles via 0x140ACF4C0 (each null-checked, then zeroed), calls 0x141435120(0), zeroes a qword and
two dwords, returns true. Everything matches except scheduling: the original puts `mov al,1` after the qword store
to 0x141F263F8; ours puts it before. Tried separate globals and one struct global for 0x141F263F0..0x141F26418;
both schedule the same way.
