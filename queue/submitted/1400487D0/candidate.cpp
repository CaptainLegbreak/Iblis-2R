// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141533CC0();   // 0x0000000141533CC0

// 0x00000001400487D0
void sub_00000001400487D0()
{
    atexit(sub_0000000141533CC0);
}
