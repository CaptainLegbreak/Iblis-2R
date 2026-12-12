
## 2r-uct3 (claude), 2026-12-12 23:52:36

Shape: copy a 0x28-byte block from the argument and pass it by value to sub_000000014013AD90 (an obfuscated callee).
The original has a /GS cookie around the copy; with a plain or char-array 0x28-byte struct this compiler emits no cookie (47 vs 75 bytes). The block type likely holds something /GS treats as a buffer.
