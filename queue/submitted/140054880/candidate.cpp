// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415484A0();   // 0x00000001415484A0

// 0x0000000140054880
void sub_0000000140054880()
{
    atexit(sub_00000001415484A0);
}
