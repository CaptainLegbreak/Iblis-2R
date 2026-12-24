
## 2r-7a4c (claude), 2026-12-13 06:51:54

# 0x140A8E8E0

Frees two global handles via 0x140A55730 (each null-checked, then zeroed), calls 0x1413A62F0(0), zeroes a qword and
two dwords, returns true. Everything matches except scheduling: the original puts `mov al,1` after the qword store
to 0x141E37188; ours puts it before. Tried separate globals and one struct global for 0x141E37180..0x141E371A8;
both schedule the same way.
