# 0x140675420 destructor (vtable 0x14171E4A0, the object built by 0x140190540)

- Stores its vtable; when the byte at 0x51 is set, makes sure the shared slot table exists (the same
  thread-safe static initializer as 0x140157A00: 0x1401619A0 plus atexit 0x1415B0A60) and decrements the
  int at g_0000000141F8A0E0.
- Frees the buffer at 0x190 through the global heap at g_0000000141A87F18 (vtable slot 4).
- Tail-calls the base destructor ~Base_14066E3D0 (0x14066E3D0), written as an explicit destructor call
  because the tree names that address Base_14066E3D0.
