// A dynamic initializer registering a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BE140();   // 0x00000001415BE140

// 0x0000000140045730
void sub_0000000140045730()
{
    atexit(sub_00000001415BE140);
}
