// A global's dynamic initializer (stands for the compiler's ??__E symbol): builds the global from a
// {name table, count} pair and registers its destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549B00();   // 0x0000000141549B00

struct sub_00000001400568B0_Span
{
    const void* pData;
    int nCount;
};

// 0x00000001415E69A0
extern const void* g_00000001415E69A0[];

// 0x0000000141DCBDC8
extern char g_0000000141DCBDC8[];

// 0x00000001408B95C0
void sub_00000001408B95C0(void* pThis, sub_00000001400568B0_Span* pSpan);

// 0x00000001400568B0
void sub_00000001400568B0()
{
    {
        sub_00000001400568B0_Span tSpan;
        tSpan.pData = g_00000001415E69A0;
        tSpan.nCount = 5;
        sub_00000001408B95C0(g_0000000141DCBDC8, &tSpan);
    }
    atexit(sub_0000000141549B00);
}
