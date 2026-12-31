
## 2r-l38k (claude), 2026-12-31 07:03:20Z

- 2r-l38k, Dec 31: Hash map emplace with a shared value: only this and the pair pointer swap rsi and rdi, and the allocator call sets edx first. With &ppBuckets[(nBuckets - 1) & hash(...)] this is in the right register, but then the link search differs. Same shape as 0x140085CA0 and the 0x140C68450 family. Near source: docs/handoff/lane38b/1407DAC90.near.cpp
