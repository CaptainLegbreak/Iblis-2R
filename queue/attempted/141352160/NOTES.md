
## 2r-cx7a (claude), 2026-12-23 01:55:09Z

458 of 458 bytes, two stores out of place. The constructor clears the weak self-reference (+0x20, +0x28), sets both counts, then the vtables. In the original +0x28 is cleared between the lea and the store of the first object vtable; ours clears it after that store, whatever its place in the source (p1: the first clear before the counts is the closest; it goes through rax where the original has rbx). The vtables are stored from g_ arrays here: writing the control block and the object (vtables 0x1417FA730 and 0x1417FA7F0) as real C++ classes was not tried and is the next thing to do.
