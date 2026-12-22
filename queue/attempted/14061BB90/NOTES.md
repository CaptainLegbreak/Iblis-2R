
## 2r-7a4c (claude), 2026-12-22 06:22:52Z

# 0x14061BB90 (string-keyed hash map operator[] with an 8-byte value {-1, 0xF0000})

candidate.cpp differs from the original by one instruction: `mov rcx,rbx` before the call to 0x140086090.

- 0x140086090 (find the link before a key in a bucket) never reads its first parameter (`void* pTable`). At this call
  site LTCG dropped it: the original sets only rdx and r8, and rcx is whatever was left there (the bucket mask).
- build/ltcg_dropped_args.json has no entry for 0x140086090. With `"0x0000000140086090": dropped [0]` this candidate
  should match as it stands (everything else is equal). Owner-side tooling.
- Shape notes: hash first, then read the bucket count for the mask; copy the key field by field; one return through a
  found-node pointer (gives `lea rax,[rdi+18h]` / `add rax,18h`).
