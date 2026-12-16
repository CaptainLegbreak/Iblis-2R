# 0x140C18100 (lane 8, 2r-l8q4)

Free callback: destroys the message at 0x50 (the generated-message destructor, vtable store written per branch as in
0x140719220), frees the name storage when its capacity sign bit is clear, then frees the object. Load the name
pointer into a local before calling the allocator getter, or MSVC loads it after the call.
