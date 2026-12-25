// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533E90();   // 0x0000000141533E90

// 0x00000001400488C0
void sub_00000001400488C0()
{
    atexit(sub_0000000141533E90);
}
