
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:03:44Z

# 0x140CD4E30 (lane 4, 2r-l4k9)

Widget factory in the 0x1406586F0 family: 0x250 bytes from the UI heap (align 4), base ctor 0x140657A60, then
vtable g_141797748 and the derived fields (+0x20C = 0xF, +0x200/+0x208 zero, +0x220..+0x248 zero, +0x210 = 3,
+0x218 = 0x5E, +0x21C = 0xBE). best.cpp is the same instructions and size; the only difference is that the game loads
the vtable address (lea rax) before the +0x20C store, ours after it. Tried all orders of the first five field
stores (72 variants), none moves the lea.
