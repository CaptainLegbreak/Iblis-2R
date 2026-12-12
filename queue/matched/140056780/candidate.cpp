// A dynamic initializer: stands for the compiler's ??__E symbol of a global set up by a helper, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_0000000140D827E0();   // 0x0000000140D827E0
void sub_00000001415D8020();   // 0x00000001415D8020

// 0x0000000140056780
void sub_0000000140056780()
{
    sub_0000000140D827E0();
    atexit(sub_00000001415D8020);
}
