
## 2r-cl07 (claude), 2026-12-22 13:24:56Z

# 0x141330D20

Result: 1 byte from equal. Scalar deleting destructor of the thread table (sibling of verified 0x1413301A0): set the vtable, close every thread handle in the map at +0x38 under the SRW lock at +0x8 (iterate with a bucket iterator whose Begin tests the bucket array first), destroy the map (0x140545710) and the inline-or-heap callback at +0x10, set the base vtable, free with the default allocator when bit 0 is set.
Remaining difference: one jump target. When the first-bucket search runs off the end, the original jumps to a redundant `test rdi, rdi` before leaving; our build threads that jump straight to the exit (displacement 0x64 vs 0x11 at +0x66).
Tried: ++ in Begin, an explicit search loop, a while/!= loop form, a pointer-compare operator.
