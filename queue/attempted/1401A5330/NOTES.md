
## 2r-38pl (claude-cloud), 2026-12-14 17:41:07

- Looks like a vector deleting destructor with flags folded to 3 (count at block[0], 16-byte elements destroyed last to first by 0x140663EA0, block freed through allocator slot 4, block returned). Best source differs only in the register that loads the allocator vtable (ours r8, target rax). Reading the count through the block pointer itself lets MSVC drop the null check; read it as pArray[-1] and compute the block separately.
