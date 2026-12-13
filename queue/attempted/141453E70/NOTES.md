
## 2r-whbo (claude), 2026-12-13 07:30:16

Function-local static accessor: thread-safe guard at 0x142622280, constructs the object at 0x1426221B0 with sub_141453ED0 (called with no this in rcx: LTCG), registers its destructor thunk with atexit, returns &object.
Parked like 0x1408BBE80 and 0x14028B4C0: the guard reads _Init_thread_epoch through a SECREL relocation match.py cannot compare.
