// A dynamic initializer: stands for the compiler's ??__E symbol of a global copied from another, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549C40();   // 0x0000000141549C40

extern int g_0000000141D3AE1C;   // 0x0000000141D3AE1C
extern int g_0000000141E76760;   // 0x0000000141E76760

// 0x0000000140056AB0
void sub_0000000140056AB0()
{
    g_0000000141E76760 = g_0000000141D3AE1C;
    atexit(sub_0000000141549C40);
}
