
## 2r-m19c (claude), 2026-12-22 11:37:55Z

Same size, 6 bytes: the capacity constant 0x8000000000000010 sits in rdx in the original (reused as the argument register afterwards) and in r8 here.
Tried: all orders of the array's three fields in both constructors, 50 forms of the emplace, automut depth 1.
