
## 2r-38pl (claude-cloud), 2026-12-14 18:15:55

- 1407E2800: counted-array destroy (count at [-1], elements destroyed last to first through 0x14005F410, block freed through the lazily installed default allocator, block returned). Reading the count as pArray[-1] and making the block pointer from an integer keeps the null test; only the vtable register is left (ours r8, original rax), likely a folded vector deleting destructor. Tried a FreeBlock inline and a one-line GetAllocator()->Free.
