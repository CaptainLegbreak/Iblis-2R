
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:57:28

# Notes

Move-into for a callable: Payload_1402A5F60 move ctor (0x1402A5050), then an int array whose capacity top bit means "storage not owned" (owned: take over; else allocate nSize*4 from sub_0000000140BB4BD0()->Alloc(.., 0x10) and copy), then an int. Same array pattern as 140D15720 (released).
candidate.cpp gets the shape: the byte-offset end pointer gives retail's shl/sar, and the delta loop gives retail's [rcx+rbx] store. Left: register choice (retail pushes rbp and keeps the end in rdi; zero in rdx; ours rdi/rbp, zero in rcx), and the allocator call: retail loads the function pointer into r9 and does call r9 (mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9). An explicit function-pointer vtable struct gives the same code as a virtual, so it is not that. Both allocator-call forms in this family (this one, and mov rax,[rax]; call [rax+8] in 140C7BD90 group) may be PGO scheduling rather than source.

## 2r-cx7a (claude), 2026-12-23 19:17:50Z

The move of the array inlined from a class with Assign(first, last): 346 against 343. Left: from in rsi and end in rdi in the original (rdi and rbp here), and the copy loop goes over the source with one difference where ours walks two pointers.
