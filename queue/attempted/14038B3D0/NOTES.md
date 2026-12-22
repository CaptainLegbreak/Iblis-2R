
## 2r-6yyw (claude), 2026-12-22 19:10:07Z

# 0x14038B3D0 (2r-6yyw)

Init of a C-style object: zeroes a 14-slot handler table at +0x270 and fills slots with
nearby functions (0x14038A590, 0x14038A6A0, 0x14038A250, 0x140389110, 0x140389A60,
0x14038AC50), sets +0x2E0 = 0x14038AF60, +0x2E8 = g_00000001419F1B60, bytes +0x12 = 1 and
+0x14 = 0, copies a zeroed 0x120-byte local block to +0x20, then +0x2F0 = 0x25, +0x15 = 5,
+0x2F8/+0x300/+0x308 = 0x14038B250/0x14038A880/0x1403893F0, re-zeroes +0xA0 (word) and +0xA4
(qword) and sets +0x18 = 0x22.

candidate.cpp produces the same instructions; only the two byte stores (+0x12, +0x14) are
scheduled differently: ours puts them among the first zeroing stores, the original right
before the memset call. Moving them in the source (before the table, after the block)
either keeps them hoisted or sinks them past the memset; a named zeroed block via memset
or `= {}` changes nothing.
