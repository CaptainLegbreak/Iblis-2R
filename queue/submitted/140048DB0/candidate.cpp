// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415347E0();   // 0x00000001415347E0

// 0x0000000140048DB0
void sub_0000000140048DB0()
{
    atexit(sub_00000001415347E0);
}
