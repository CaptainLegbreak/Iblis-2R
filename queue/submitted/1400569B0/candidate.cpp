// A global's dynamic initializer (stands for the compiler's ??__E symbol): builds the global from a
// {name table, count} pair and registers its destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8320();   // 0x00000001415D8320

struct sub_00000001400569B0_Span
{
    const void* pData;
    int nCount;
};

// 0x00000001416CE910
extern const void* g_00000001416CE910[];

// 0x0000000141EBB198
extern char g_0000000141EBB198[];

// 0x000000014092AB90
void sub_000000014092AB90(void* pThis, sub_00000001400569B0_Span* pSpan);

// 0x00000001400569B0
void sub_00000001400569B0()
{
    {
        sub_00000001400569B0_Span tSpan;
        tSpan.pData = g_00000001416CE910;
        tSpan.nCount = 5;
        sub_000000014092AB90(g_0000000141EBB198, &tSpan);
    }
    atexit(sub_00000001415D8320);
}
