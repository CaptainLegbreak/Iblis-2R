# 0x1407C68F0 (lane 8, 2r-l8q4)

Singleton getter. The atexit thunk at 0x1415B9C50 calls 0x140069EC0 on the object and then 0x14006A120 on +0x20,
so the destructor is user-written (calls 0x140069EC0) and the member at 0x20 has its own destructor; EQUAL first try.
