
## 2r-8osc (claude), 2026-12-23 23:47:42Z

Logic complete. Left: the original's frame is 0x20 larger: 0x30..0x3F is unused and the first three parameters' home slots aren't used for saved registers (rbx is in the fourth), as if the parameters had their address taken by something that was removed later (a closure?); and pComponents/pColors are in r14/r15, swapped in ours. The six-byte look is built in one struct and copied to another (assign the returned struct).
