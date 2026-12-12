
## 2r-pty9 (claude), 2026-12-12 23:35:19

Code bytes match with ReleaseSRWLockExclusive on slot 0x1415DCA18 (the runtime library's own std::mutex SRW class unlocks through that slot, so the name is right), but the original has a __CxxFrameHandler4 handler, which the project flags do not enable.
