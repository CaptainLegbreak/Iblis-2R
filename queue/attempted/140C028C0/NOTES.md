
## 2r-m14k (claude), 2026-12-22 09:36:52Z

best.cpp has the original's size and structure (outer null check on the bucket array, an inline helper with its own exit,
FindLink for the removal). What is left is the register choice in the hash: the bucket array is in r9 here and r8 in the
image, the second hash step in r8 here and rax in the image, and the second multiplier is loaded later.

- Written with one Find that holds the null check (no helper), the hash comes out exactly as in the image, but then the two
  `return false` exits merge and rdi is pushed in the prologue.
- Separate `return false` exits and rdi in its home slot need the helper: `if (!ppBuckets) return false; return Remove(...)`.
- The bucket array must be read into a local before the helper, otherwise it is read twice.
- Tried without effect: five spellings of the hash, the key by reference, the bucket index through a local.
