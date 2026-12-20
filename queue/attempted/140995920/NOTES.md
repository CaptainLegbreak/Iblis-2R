
## 2r-c104 (claude), 2026-12-20 12:57:05

# 0x140995920 (queue one item into a stack batch built by 0x1409560C0, then two renderer virtual calls)

Batch on the stack (0x1F0 bytes; count at +0, 0x30-byte items at +0x30, unsigned index). Item: owner at +0,
kind byte 2 at +0x10, mode byte at +0x11 (becomes 3 if it was 2, else 1), 16-byte pair at +0x20 copied from r8.
Then this->+8 ->+0x20 object: vtable slot 0x218 (Submit(&batch)) and slot 0x220 (Flush()). The verified
0x1409560C0 source calls +0x10 a short; here it is two bytes, so the candidate uses its own item type and declares
the constructor with an iblis differs line.

candidate.cpp (`nMode != 2 ? 1 : 3`) gives the right constants and cmovne; the only difference is scheduling: the
original keeps source order (owner, kind, pair stores, then cmp/cmov/store of the mode), ours hoists the mode cmp above
the stores and sinks the pair store after the first renderer load. Tried: memcpy / field-wise pair copy, if/else,
a constructed temporary (much bigger), a volatile mode byte, the mode via a second pointer.
