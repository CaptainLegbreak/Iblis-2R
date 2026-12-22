
## 2r-m14k (claude), 2026-12-22 12:10:56Z

Two lines left: the original loads the entity list's end (+0x38), then nParent, then its begin (+0x30); ours loads begin first. Everything else came from passing the arguments of 0x140554000 and 0x14055EFE0 through forceinline wrappers. Tried for the check: real std::vector with size()/operator[], size() first, index as 32 and 64 bit, begin/end in locals either way round, the check behind another inline.
