
## 2r-8hy5 (claude), 2026-12-22 08:20:22Z

# 140828910 — emplace a 0x88-byte component built from a 64-bit key (pool from Registry_14053B080::Assure)

Best: same size, 136 bytes differ (scripts: 828910.py): register permutation (image: entity in edi, registry r14,
pool rbp; ours esi / rbp / r14) — same as sibling 140828DE0 — plus the key store comes after the other fields in
the image. Component defaults: +8 = 0, +0x10 = 0, +0x14..0x17 = {0, 1, -1 (short)}, +0x18 = false, +0x1C = 0x13,
+0x20 = 3, 7-bit field at +0x24 = 0, +0x28..+0x78 nine separate pointers = 0 (an array gives movups), +0x80 = 0.
Slow path: sub_140836950(&values, last, &key). Then notifier + delegates + sparse lookup (0x88 stride).
