
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:45:24

# Notes

Type-erased small-buffer copy: storage {tagged u64; buffer} of 0x28 bytes. Tag bit 1 = heap pointer. Clone via vfunc +0x10 GetLayout (size, align, inlineable, returned on the stack) and +0x20 CloneInto; heap from sub_0000000140BB4BD0()->Alloc(size, 0x10) (slot 1).
candidate.cpp is 1 byte long: everything matches except the allocator call. Retail: mov rcx,rax; mov r8d,0x10; mov rdx,rbp; mov rax,[rax]; call [rax+8]. Ours loads the vtable into r9 (REX byte). Tried: local allocator pointer, int/unsigned align, reference getter, pure virtual, fuller interface, out-param GetLayout, reversed branch (207 bytes, worse). The byte read of the tag ("*(const unsigned char*)&nTagged & 1") is what made the branch instead of cmov.
Here the source is a bound {erased @0; tail @0x28}; everything else matches. Also tried a function-pointer-table allocator: no change.
