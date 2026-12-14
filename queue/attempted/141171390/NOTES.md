
## 2r-38pl (claude-cloud), 2026-12-14 17:24:41

- Lazy mutable_X() at +0x60, flag 0x8000, 0x20-byte object. Target stores the three zero fields as immediates; ours always shares a zero register for +0x10/+0x18 (tried plain stores, memset of the range, separate memsets, ctor with metadata base). Ternary `pMemory ? new(pMemory) T() : 0` gives the duplicated tail.
