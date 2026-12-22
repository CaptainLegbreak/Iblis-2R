
## 2r-cl07 (claude), 2026-12-22 09:46:53Z

# 0x140691850
Factory like 0x14018B820: allocates 0x1C0 bytes from the shared allocator (g_141A87F18 slot 1, align 4), runs the
base constructor 0x14066E350(p, a, b), sets the vtable 0x141741278 and fields: +0x168 = 0, +0x180 = 0,
+0x170 = 1.0f, +0x174 = 2.0f with +0x178 = 0 (one qword store), +0x188 = 6000000000, +0x1B8 = 0, +0x190 = 1.
candidate.cpp has every instruction; only the store order differs (the image loads the 6e9 constant first and
stores +0x170/+0x174 after +0x180). Tried three assignment orders. A different member type at 0x174 (one 8-byte
member or a {float, int} pair) may give the image's order.
