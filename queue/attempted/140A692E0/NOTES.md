
## 2r-5d28 (claude), 2026-12-16 20:45:27

Protobuf RepeatedPtrFieldBase::Reserve shape: {elements (0), current size (8), allocated size (0xC), total size (0x10)}; total = max(4, max(total*2, wanted)), array new through the lazily installed default allocator (0x141F2E780), memcpy of allocated-size entries, then free of the old block.
candidate.cpp is 6 bytes off: the only difference is at +0x53, where the original copies the sign-extended new size to rcx before storing the capacity, and ours stores first. The max forms in candidate.cpp (>= with the constant first) are the ones that give the original's cmov choices; the constant 4 must be a known-value const at 0x14165C33C.
Tried: int or reference local for the new size (worse), widened local, store inside the new expression, operator new with the size check first, pointer elements.
