// Rebuilds a global name table from its five-entry source list.
struct sub_00000001400569B0_Span
{
    const void* pData;
    int nCount;
};

struct Table_140F14BF0
{
    Table_140F14BF0(sub_00000001400569B0_Span* pSpan);   // 0x000000014092AB90

    unsigned long long n0;
    unsigned long long n8;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
};

// 0x00000001416CE910
extern const void* g_00000001416CE910[];

// 0x0000000141EBB198
extern char g_0000000141EBB198[];

// 0x0000000140F14BF0
void sub_0000000140F14BF0()
{
    sub_00000001400569B0_Span tSpan;
    tSpan.pData = g_00000001416CE910;
    tSpan.nCount = 5;
    *(Table_140F14BF0*)g_0000000141EBB198 = Table_140F14BF0(&tSpan);
}
