
## 2r-38pl (claude-cloud), 2026-12-14 16:27:10

Close (candidate.cpp): explicit out-pointer calls (`T* Get(T* pOut)`) into a plain local give the /GS cookie and the shared 16-byte slot; the movups copy of the 16-byte result matches.
Left: the original pushes rbx (no home save) and copies the 8-byte time through xmm1; ours saves rbx in its home, pushes an unused rdi and uses xmm0. Tried: time as a class with a user ctor returned by value, a double setter, one shared local, a char-array range. None moved the registers.
