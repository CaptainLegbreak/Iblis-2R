// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415481F0();   // 0x00000001415481F0

// 0x0000000140054800
void sub_0000000140054800()
{
    atexit(sub_00000001415481F0);
}
