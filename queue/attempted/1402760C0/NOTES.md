
## 2r-7a4c (claude), 2026-12-22 12:17:49Z

# 0x1402760C0 notes

Item unique-id reader: when the item has one and the save version is above 0x56 and the next bit is set,
reads a 16-byte id. Versions up to 0x60 kept two 32-bit words (a third, ignored, above 0x5D): the id is
then 8 zero bytes and the two words' bytes; later versions read 16 bytes of 8 bits. Stores it in the item
data (+0x1C, flag +0x2C) for an item unit.

candidate.cpp has the same logic and blocks (307 vs 310). Still different: register assignment (the
original keeps item/reader/version in rbp/rdi/r14 and shrink-wraps rbx/rsi into the branches; ours uses
rbx/rsi/rdi in the prologue) and the order of the byte stores of the two words. Not tried further.
