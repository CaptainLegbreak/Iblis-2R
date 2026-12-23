
## 2r-cx7a (claude), 2026-12-23 21:52:20Z

18 bytes at +0x45A: the original dropped the third argument of 0x14132FAA0 (always 0), so it keeps the stream in r8 over that call; ours has r10 and two instructions in another order. Also needs argument 0 of 0x140B760A0 reviewed (its body never reads it). Everything else is equal
