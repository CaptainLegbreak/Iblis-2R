// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141547D30();   // 0x0000000141547D30

// 0x00000001400546C0
void sub_00000001400546C0()
{
    atexit(sub_0000000141547D30);
}
