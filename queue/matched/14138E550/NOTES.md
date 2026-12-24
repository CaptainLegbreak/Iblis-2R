# 0x14138E550

Scalar deleting destructor: when the kind at 0x28 is set, deletes the owned object at 0x20 if the kind is 3, then clears the kind; destroys the member at 0x08 with the runtime helper, restores the base vtable and frees itself through the lazily installed default allocator on bit 0.

- Allocator idiom copied from queue/matched/14139B9C0.
