
## 2r-5d28 (claude), 2026-12-12 22:50:18

Copies 0x48 bytes from r8 into a stack local and discards it (dead copy kept). Any C++ form we tried (local copy, by-value inline helper) is optimized away to a bare ret. Probably left by LTCG after inlining removed the use.
