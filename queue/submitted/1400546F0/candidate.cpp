// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141547E10();   // 0x0000000141547E10

// 0x00000001400546F0
void sub_00000001400546F0()
{
    atexit(sub_0000000141547E10);
}
