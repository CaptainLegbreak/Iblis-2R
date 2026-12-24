// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152C000();   // 0x000000014152C000

// 0x000000014003F7F0
void sub_000000014003F7F0()
{
    atexit(sub_000000014152C000);
}
