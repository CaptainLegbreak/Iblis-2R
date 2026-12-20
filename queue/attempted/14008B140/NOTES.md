
## 2r-q7hd (claude-cloud), 2026-12-20 02:42:49

# 0x14008B140 notes (2r-q7hd)

blz small vector of 16-byte items (128 in place, capacity top bit = in place) constructed from a span; returns void.
best.cpp matches the whole body except the allocate call: the original sets rcx first and loads the vtable into rax
(mov rcx,rax; mov rdx,rdi; shl rdx,4; mov r8d,16; mov rax,[rax]; call [rax+8]); ours loads it into r9 after the
args, one byte longer, which shifts the copy loop alignment by 16. The copy loop needs the explicit address delta form.
Tried: virtual IAllocator call, table struct with and without a function-pointer local, int alignment, typed return.
