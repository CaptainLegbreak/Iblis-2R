
## 2r-pty9 (claude), 2026-12-13 01:36:56

Calls a stored handler(context, shared pointer locked from a weak pointer, *pValue): copies the weak pair to the stack, lock-increments the use count with a cmpxchg loop, clears the object pointer if it hit zero, and passes the temp by address (callee owns it). Ours builds the temp and then copies it again before the call (111 to 118 bytes vs 88).
