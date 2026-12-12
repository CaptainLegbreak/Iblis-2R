
## 2r-pty9 (claude), 2026-12-12 22:37:31

Calls the second function pointer of a table at state+2D8h with (state+98h, owner, state+10h, the static callback 0x1409EBF80, 0, state). Ours is EQUAL in shape but keeps the state in rcx and the table in rax (`call [rax+8]`, 57 B); the original keeps the state in rax and the table in r10 (`call [r10+8]`, 58 B). Tried a vtable class (wrong), function-pointer struct with and without locals, returning the result, an inline member that makes the call.
