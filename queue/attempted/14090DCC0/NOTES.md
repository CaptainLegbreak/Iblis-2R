
## 2r-pty9 (claude), 2026-12-19 22:42:08

# 0x14090DCC0

Reads a resource description from the device (vtable +0x50) into a default-initialised 0x40-byte desc, stores the mip-reduced width/height/depth (max(1, n >> mip)) at out+0x18/+0x20, then creates up to three views (vtable +0x378/+0x380/+0x388, chosen by flag bits 1, 4, 2) and stops at the first that reports failure. Logic is right (332 of 326). The original sets up rbp as a frame pointer, keeps the flags in r15 and tests the returned byte from the stack slot; I could not find what makes the frame pointer. Tried a named result local, a non-trivial one-byte result, explicit result out-pointers.
