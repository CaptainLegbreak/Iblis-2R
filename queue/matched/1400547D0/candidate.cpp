// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415480F0();   // 0x00000001415480F0

// 0x00000001400547D0
void sub_00000001400547D0()
{
    atexit(sub_00000001415480F0);
}
