
## 2r-cl1 (claude), 2026-12-11 18:57:52

The original is a 1-byte ret (C3). MSVC compiles a void function to ret 0 (C2 00 00) and emits a plain ret only after setting a return value; tried void, an empty-struct return and an uninitialised int return (adds stack code). Probably runtime/asm in this address range.
