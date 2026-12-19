
## 2r-uct3 (claude), 2026-12-19 21:38:22

Scalar deleting destructor with no vtable store: frees the string at +0x90 (capacity at +0xA0, negative means inline) through sub_140BB4BD0's allocator, runs sub_1407C28C0 on the member at +0x10, then when bit 0 is set frees `this` through the default allocator with a null check (`test rdi,rdi` after the allocator install).
The logged source has every instruction in the same order (144 bytes). The original also saves rsi and rbp and keeps the flags in ebp, restoring rsi right after the call to 0x1407C28C0 without using it (10 bytes more). That looks like a register freed by something inlined and then optimised away, so the real source probably has a little more in the member destructor.
Twin of 0x14111FF40 with the same unexplained rsi/rbp saves; solve them together.
