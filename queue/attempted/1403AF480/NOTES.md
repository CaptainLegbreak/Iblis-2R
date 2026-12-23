
## 2r-l26c (claude), 2026-12-23 15:20:47Z

Everything is right except the order of two moves before the two calls of 0x14035D530 (its third argument is dropped by the
link, table entry 0x14035D530 arg 2): the original has `mov rdx,rbx; mov [rsp+20h],value`, ours the other way round, because the setup of r8
takes a place in the schedule. The stand-in (lane26-standin) does not solve it: with 0x73 the stack slot of the last argument moves instead.
About 140 types and values for the argument tried, also a float and an address. The original looks scheduled without any r8 setup.
0x14031E2C0 has the same block before its call.
