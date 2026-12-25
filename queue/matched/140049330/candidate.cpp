// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415352D0();   // 0x00000001415352D0

// 0x0000000140049330
void sub_0000000140049330()
{
    atexit(sub_00000001415352D0);
}
