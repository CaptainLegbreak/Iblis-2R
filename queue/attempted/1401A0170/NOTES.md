
## 2r-m14k (claude), 2026-12-22 13:20:13Z

2r-m14k: same length, one instruction moved. Built on the inlined open/close/toggle panel body of 0x140155EB0 (see 0x1401560B0 for the version with every panel's side call). Before 0x1400A0460 the original sets ecx first, then r8b and edx; ours sets ecx last. 36 forms of the check, the call and the loop and 1000 automatic rewrites do not change it. 0x140229670 shows the usual order with the same zero register.
