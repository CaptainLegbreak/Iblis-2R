
## 2r-5d28 (claude), 2026-12-19 23:24:29

# 1409B32F0 push_back of a counted owner reference

best.cpp is the same size as the original (381 bytes). Only the allocate call differs: the original moves the
allocator into rcx before computing the byte count and loads the vtable back into rax (`mov rax,[rax]; call [rax+8]`),
ours computes the byte count first and loads the vtable into r9. Tried: struct-of-pointers vtable, the function pointer in
a local, the byte count in a local before and after getting the allocator. Placement new must come from <new>
(a user placement new adds null checks).
