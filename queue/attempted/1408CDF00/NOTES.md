
## 2r-cx7a (claude), 2026-12-22 03:01:44Z

184 of 185 bytes. A member function returning an index by value (this in rcx, result in rdx). The original saves r14 and never uses it (as 0x140E918B0 does); ours puts this in r15 and loses the second compare of the old size with the new one before the fill loop.
