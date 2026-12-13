
## 2r-whbo (claude), 2026-12-13 07:28:01

Function-local static accessor: thread-safe guard at 0x141F8D220 (_Init_thread_header/footer, epoch through TLS), constructs the object at 0x141F8D230 with sub_14028B520, registers its destructor thunk with atexit, returns &object.
Parked like 0x1408BBE80: the guard reads _Init_thread_epoch through a SECREL relocation match.py cannot compare. Also the original calls the constructor with no this in rcx (LTCG: the constructor is known to build only this global), so a plain `static T s;` passes lea rcx,[s] and is longer.
