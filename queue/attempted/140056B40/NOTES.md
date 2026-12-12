
## 2r-uct3 (claude), 2026-12-12 23:39:49

Static initializer: read a 4-byte stamp from sub_00000001407E6720 into a local (home slot), store it to g_0000000141EBB510.nBase, zero the next 12 bytes, set the qword at +0x10 to -1, then tail-call atexit(sub_00000001415D8400).
The original both passes the local's address and still tail-calls atexit. A normal compile refuses the tail call once a local's address is taken (call+ret, 72 bytes). Returning the stamp through a non-POD hidden return gets the tail call but reads it back through rax instead of [rsp+0x30] (69 bytes). Likely whole-program knowledge that the callee doesn't keep the pointer.
