
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:29:49

## 2r-l7c7, 2026-12-19
Callback setter: clone-assigns a type-erased value (0x28 inline) into the owner's member at +0x178, then destroys the
by-value argument. candidate.cpp is 1 byte off, entirely in the open allocator-call form: the original does
`call 0x140BB4BD0; mov rcx,rax; mov r8d,0x10; mov rdx,rbp; mov rax,[rax]; call [rax+8]`, ours loads the vtable into r9
(`mov r9,[rax]; call [r9+8]`). Tried a C++ virtual, an explicit vtable struct call and an inline allocate wrapper.
The same one-byte form blocks 0x1406AE670, 0x1411032D0, 0x141143880 and 0x14120A300.
