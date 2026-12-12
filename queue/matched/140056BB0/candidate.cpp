// A dynamic initializer: stands for the compiler's ??__E symbol of a global copied from another, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8460();   // 0x00000001415D8460

extern int g_0000000141E2A0CC;   // 0x0000000141E2A0CC
extern int g_0000000141F659D0;   // 0x0000000141F659D0

// 0x0000000140056BB0
void sub_0000000140056BB0()
{
    g_0000000141F659D0 = g_0000000141E2A0CC;
    atexit(sub_00000001415D8460);
}
