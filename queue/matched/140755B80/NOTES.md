# 0x140755B80 (lane 8, 2r-l8q4)

Singleton getter. The atexit thunk at 0x14152B4B0 calls 0x140064970 on the object and then 0x140064AF0 on +0x20,
so the destructor is user-written (calls 0x140064970) and the member at 0x20 has its own destructor; EQUAL first try.
