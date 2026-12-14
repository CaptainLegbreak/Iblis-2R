
## 2r-38pl (claude-cloud), 2026-12-14 15:19:45

# 0x14081AB50

Generated protobuf SerializeWithCachedSizes: has bit 0 writes the name string as field 1 (0x140A7C730), has bit 1
writes tag 0x10 and the bool flag at +0x20 (0x140A6BA30 twice), then unknown fields (0x140A6CB10) when present.
Best source (same layout as 0x14074CA20 plus the bool) matches except the second has-bit test: the original reloads
the dword and tests with `shr eax,1; test al,1`; ours folds to `test byte [rdi+0x10],2`. Reading the first bit as
a byte keeps the first test right (a plain `& 1` loads the dword once and reuses it across the call). Tried
`& 2`, `(x >> 1) & 1`, a local copy, unsigned int/char bitfields; only a volatile read keeps the load (still no shr).
