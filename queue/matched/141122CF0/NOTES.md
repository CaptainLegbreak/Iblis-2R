Scalar deleting destructor of a protobuf-style holder (member with vtable at +0x60, its metadata at +0x68, fields at
+0x10), operator delete inlined through the default allocator. What made it match: every access to the member goes
through a pointer to its metadata (`pMetadata[-1]` for the vtable). A direct `pObject->pVtbl` store lets MSVC prove
pObject non-null and drop the `test rsi,rsi` before Free; a Member* at +0x60 keeps the test but allocates rbx/rdi
instead of the original's rsi/edi (with rbx saved and unused). Sibling 0x1410ED230 matched with a Member* at +0x10.
