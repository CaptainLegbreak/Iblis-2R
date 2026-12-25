
## 2r-l38k (claude), 2026-12-25 05:02:58Z

Nearly there: with 0x1400C0A60 called with some first argument the unit is right but for (a) pUnit, which stays in rdx here and is moved to r10 at entry in the original (all of the loop's and the switch's registers
follow from that), and (b) the order of the two squares after cosf.
0x1400C0A60 needs its argument 0 in the dropped-arguments table too: its matched source calls it pUnused, and rcx isn't set here. No request is filed yet.
What mattered: the player index is a 64 bit local; a reference to the player's entry (0xB8 bytes from +0xD2C) taken before the switch gives the early imul; the loop over g_0000000141C79000 with a pointer that runs along;
the switch on the unsigned unit type; the test is `x == 0 || y == 0`, not `&&`.
Tried for (a) without effect: copies and references of the parameter, 14 forms of the loop, position / facing helpers as in 0x1400C0A60, four first arguments, a 100 s walker.
