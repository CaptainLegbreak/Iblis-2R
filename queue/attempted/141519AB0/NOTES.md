
## 2r-cx7a (claude), 2026-12-22 04:09:34Z

612 of 612 bytes, 6 differ: the string constructor's capacity constant is in r12, ours in r15. A generated MergeFrom with two string fields (contrib/families/pbmerge); the same functions with a scalar field besides match. 19 more functions of this shape differ in the same 6 bytes. Tried GetAllocator with a local and with placement new, the D2R/Allocator.h classes, a class operator new, protobuf's own accessors, C++17.
