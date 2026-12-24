
## 2r-cx7a (claude), 2026-12-23 21:56:54Z

two LogMessage objects share one stack slot in the original (frame 0x178) and have one each in ours (0x278); they share it in ours only when the local LogSource's destructor has no branch. Everything else is in place
