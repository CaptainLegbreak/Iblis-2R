
## 2r-rb01 (claude), 2026-12-21 18:40:09Z

# 1408DC8A0

Twin: 1409994F0 (matched). Target is the same global-capacity grow helper for 16-byte elements.
Best source: 113 bytes, 17 bytes differ. The capacity arithmetic is the same, but the compiler swaps the registers for the loaded old bitfield and the bit-field merge temporary (`rax`/`rcx`): target keeps old in `rcx` and temporary in `rax`, candidate keeps old in `rax` and temporary in `rcx`. All bytes after +0x37 and before match; tried a local old value, which changed size to 100 and did not match. Released.
