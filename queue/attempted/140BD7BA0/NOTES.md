
## 2r-7a4c (claude), 2026-12-22 08:53:23Z

# 140BD7BA0 setjmp-guarded decode with a flush callback

Bytes are EQUAL with equal_but_setjmp_name.cpp (and best.cpp): a Job struct {int* pnOutput; void*; void** ppOutput; void*; Decoder} whose Decoder (jmp_buf at +0x30, flush callback, 0x1000-byte buffer) is passed to 140BD78D0.
Only blocker: the compiler emits the setjmp intrinsic as a call to `_setjmp` (`<setjmp.h>`) or `_setjmpex` (`<setjmpex.h>`), and the image's 0x1415AAA30 is `__intrinsic_setjmpex` in the verified tree / library_functions.json. match.py asks for a marker on `_setjmp`; consistency.py then refuses the name (`// iblis: differs` does not apply to names from the tree). Calling `__intrinsic_setjmpex` by name loses the intrinsic (no frame argument), 251 bytes.
Needs a tool change: treat `_setjmp`/`_setjmpex` as the runtime's `__intrinsic_setjmpex` (as for other runtime symbols needing no marker).
