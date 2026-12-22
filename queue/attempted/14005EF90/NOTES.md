
## 2r-6yyw (claude), 2026-12-22 10:52:22Z

# 0x14005EF90 (2r-6yyw)

String assign-format with a va_list. It is 0x14005EE10 (append, verified) with a set in place of the append. Its
counting-writer inline is taken from there, and one shared tail stores the size (0, or the count).

3 bytes off, in two spots:
- The writer's terminator for a full buffer. The original computes it as `mov rdx,[pBegin]; dec rdx; add rdx,rcx`;
  every source shape I tried (the verified `pBegin + nCapacity - 1`, `pBegin - 1 + nCapacity`, `&pBegin[nCapacity - 1]`,
  an index store, the pCursor-update form) gives `dec rcx; add rcx,[pBegin]` or an indexed store. This byte pattern
  occurs only twice in the image, here and at 0x1400AFC53 (not in the queue).
- The epilogue moves `mov rax, rdi` ahead of the restores in the original.
