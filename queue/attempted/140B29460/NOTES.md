
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 03:27:23

# 0x140B29460

Scalar deleting destructor: vtable g_141776C30, release the child at 0x138 (0x140B1FE80), free the blz buffer at 0x08 (capacity at 0x18 >= 0) through 0x140BB4BD0 slot 4, then free itself through the default allocator when bit 0 is set.
Best source (plain statements, FreeBuffer helper) differs in two places: MSVC shrink-wraps the rbx save into the buffer block (the original saves rbx/rsi in the prologue), and our Free call sets rdx/rcx before loading the vtable into r8 (the original loads r8 first). Real destructors (~Buffer, ~Object) get the r8-first order only when the buffer pointer is read after the allocator call, which the original does not do. An explicit vtable struct changed nothing.
