// A dynamic initializer: stands for the compiler's ??__E symbol of a global copied from another, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8410();   // 0x00000001415D8410

extern int g_0000000141E2A0CC;   // 0x0000000141E2A0CC
extern int g_0000000141EBB528;   // 0x0000000141EBB528

// 0x0000000140056B90
void sub_0000000140056B90()
{
    g_0000000141EBB528 = g_0000000141E2A0CC;
    atexit(sub_00000001415D8410);
}
