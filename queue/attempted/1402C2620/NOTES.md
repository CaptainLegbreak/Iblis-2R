
## 2r-8hy5 (claude), 2026-12-14 05:20:48

Function-local static accessor: thread-safe init (_Init_thread_header/_footer, guard g_141F8D850) of a 0x20-byte object at g_141F8D820 (int -1 at +0, int 0 at +4, 16 zero bytes at +8 via movdqu, qword 0 at +0x18), with its destructor registered through atexit; returns &object. Parked: the guard reads _Init_thread_epoch through a SECREL relocation (gs:[0x58], offset 0x18), which match.py cannot compare yet (same as 0x1408BBE80 in MATCHING_LESSONS). Needs owner support for SECREL.
