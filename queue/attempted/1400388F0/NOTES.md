
## 2r-8hy5 (claude), 2026-12-21 04:13:06Z

# 1400388F0 — dynamic initializer of a settings block (two strings via 14005CDA0, flags, four 0xFF levels)

Best: candidate.cpp (individual marked globals, 187 vs 191). The original stores the int at 0x141A88218 as an
immediate 0 even though eax is already 0, and keeps the four 0xFF stores last. As a float the 0xFF order is right
but the other zeros become immediates (200); as an int (plain, volatile or a 4-byte memset) one 0xFF store moves
up and the 0x218 store goes through eax. Probably a member of a struct global initialised in its constructor.
