
## 2r-7a4c (claude), 2026-12-13 07:22:38

# Notes

Protobuf _InternalSerialize for a message with one sub-message field (default instance through a
global pointer's +0x18) and unknown fields (tail call to 0x140A6CCA0 with the target). The original
keeps the target in rdx from entry and moves it to r8 only right before the write call; our compiler
moves it to r8 at entry, so the field load and every later register differ. Tried a has-bits local,
a direct bit test, an explicit field local, a swapped ternary and a separate output local. See also
queue/attempted/1411FA910 (26 compiles, same register flow).
