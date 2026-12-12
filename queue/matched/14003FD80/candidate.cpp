// A dynamic initializer: stands for the compiler's ??__E symbol of a global set up by a helper, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_0000000140848050();   // 0x0000000140848050
void sub_00000001415BACE0();   // 0x00000001415BACE0

// 0x000000014003FD80
void sub_000000014003FD80()
{
    sub_0000000140848050();
    atexit(sub_00000001415BACE0);
}
