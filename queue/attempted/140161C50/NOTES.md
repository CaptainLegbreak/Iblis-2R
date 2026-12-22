
## 2r-uct3 (claude), 2026-12-22 03:50:59Z

# 0x140161C50 — constructor: four small hash sets plus zeroed members; returns this

Best source: candidate.cpp (constructor with in-class initializers; 325 vs 334 bytes, 33 diff lines).

- Hash set (size 0x30): +0 tag pointer (g_14171D528), +8 bucket count 8, +0x10/+0x18 zero (original stores +0x18 first),
  +0x20 max load 1.0f, +0x24 untouched, +0x28 bool. Sets at 0x38, 0x70, 0xA0, 0xD0; int at 0x68.
- Object head: 0 = 8, 0x08/0x10 zero, 0x18 = 1.0f, 0x20..0x37 zero; 0x100 untouched; zero runs at 0x110, 0x140, 0x170, 0x1B8
  with bools at 0x108/0x130/0x168/0x1B0, int pair + short at 0x134/0x13C.
- Remaining: original rematerializes the tag with a second lea, then zeroes rax and uses it for the tail stores and
  moves rcx to rax last; ours keeps rax = tag and returns early. Stores at 0x30 and 0x68 land late in ours.
  A set constructor body that writes nSize before pBuckets fixes the +0x18/+0x10 order but scrambles the rest.
- Family: store scheduling.
