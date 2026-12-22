
## 2r-c104 (claude), 2026-12-22 11:43:24Z

InsertGap for one element of a global vector (0x141E4B1D8), element 0xE8 bytes: {int, string, int, buffer, bool}, members flat in the element.
best.cpp: 152 of 152 instructions, one spot left: the capacity merge starts from the old value, the original from the new one
(operand order, decided by how many locals the compiler has numbered; it flips between 600 and 700 more, tested with padding only).
The copy into the raw tail (else branch) is inline in the original, the other three copies call 0x1405C0230.
