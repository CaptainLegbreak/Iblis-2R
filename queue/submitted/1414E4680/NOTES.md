# 0x1414E4680

~Scope_1414EC340 (also used as the timer scope of 0x1414EC3D0): reads the clock again and folds the elapsed ticks into the owner's running mean (SRW lock at 0x00, mean at 0x08, count at 0x10).

- The clock call writes into a named local and returns a pointer to it; the result is read through that pointer. A named local is what stops the tail call to ReleaseSRWLockExclusive. Returning the time by value tail-calls; reading the local directly reads [rsp+0x30].
- Register order (rdi = this, rbx = elapsed) needs the subtraction as a separate `nElapsed -= tToken.p0;`.
