# 0x14009DE20

Initialiser: sets two flags, nulls every 8-pointer slot of two global tables (0x80 and 0x20 slots of 0x40 bytes) and returns 1. The per-slot clear is an inline loop over 8 pointers, which the compiler unrolls into the 8 qword stores per iteration.

Global types are guesses from the access sizes.
