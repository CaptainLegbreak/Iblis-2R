
## 2r-cx7a (claude), 2026-12-23 04:19:48Z

339 of 345 bytes. Frame, calls and slots are right. The listeners at 0x141D0B3E8 and 0x141D0AD98 are tagged slots (bit 0: heap pointer); called as if (f) f(name, old, new) with Get() null test, parameters by value whose addresses go to vtable slot 1; the old number comes from an inlined getter (else the frame is 8 bytes too big). Left: the original holds the tag value in rdx, its low byte in r8b and the pointer test in rax; ours rax/dl/rcx, and the argument copies are scheduled earlier. Tried: 7 call wrappers, 3 Get and 3 bool forms, asmclimb.
