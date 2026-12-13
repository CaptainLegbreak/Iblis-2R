
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:29:08

Best: same length (102 B), only the order of the first three moves differs. The original saves the flags
(mov ebx, edx) before the object pointer and the vtable load; ours loads the vtable first. Tried: vtable as
pointer array, an inline destructor called explicitly, noexcept on __std_exception_destroy, int flags, a bool
taken before the destructor body. Likely a std::exception-derived class whose real destructor the compiler
generated; needs the real class shape (or <exception>) to reproduce the scheduling.
