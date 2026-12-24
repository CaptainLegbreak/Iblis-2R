
## 2r-whbo (claude), 2026-12-13 07:30:16

Function-local static accessor: thread-safe guard at 0x1425326B8, constructs the object at 0x1425326C0 with sub_1413C5890 (called with no this in rcx: LTCG), registers its destructor thunk with atexit, returns &object.
Parked like 0x1408BBE80 and 0x140244490: the guard reads _Init_thread_epoch through a SECREL relocation match.py cannot compare.
