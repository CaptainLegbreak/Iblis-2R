# 0x140605B70 destructor (vtable 0x141632330, the object built by 0x1401597E0)

- Stores its vtable; when the byte at 0x51 is set, makes sure the shared slot table exists (the same
  thread-safe static initializer as 0x14012C910: 0x140135760 plus atexit 0x1415222E0) and decrements the
  int at g_0000000141E9ACD0.
- Frees the buffer at 0x190 through the global heap at g_0000000141998D18 (vtable slot 4).
- Tail-calls the base destructor ~Base_1405FEA90 (0x1405FEA90), written as an explicit destructor call
  because the tree names that address Base_1405FEA90.
