// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BE130();   // 0x00000001415BE130

// 0x0000000140045720
void sub_0000000140045720()
{
    atexit(sub_00000001415BE130);
}
