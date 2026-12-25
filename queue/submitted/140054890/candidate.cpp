// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415484E0();   // 0x00000001415484E0

// 0x0000000140054890
void sub_0000000140054890()
{
    atexit(sub_00000001415484E0);
}
