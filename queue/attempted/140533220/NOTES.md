
## 2r-q7hd (claude-cloud), 2026-12-20 02:57:44

# 0x140533220 notes (2r-q7hd)

Same small-vector-from-span constructor as 0x14008B140, with 8-byte items and 64 in place; returns this.
best.cpp matches everything except the allocate call sequence (which then shifts the loop alignment):
the original sets rcx = allocator first, then rdx/r8, and loads the vtable into rax (call [rax+8]).

Findings: `// iblis: std:c++17` gives exactly that order when the copy loop is the plain pointer loop
(see 0x1400DB690's note: C++17 evaluates the receiver before the arguments), but the plain loop then
compiles to a pointer IV instead of the original's address-delta loop. With the explicit delta loop the
call reverts to loading the function pointer into r9 first. Tried __forceinline, a local allocator
variable, storing pData before reading it back, and C++14.
