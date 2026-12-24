// Rebuilds a global name table from its five-entry source list.
struct sub_00000001400568B0_Span
{
    const void* pData;
    int nCount;
};

struct Table_140E908C0
{
    Table_140E908C0(sub_00000001400568B0_Span* pSpan);   // 0x00000001408B95C0

    unsigned long long n0;
    unsigned long long n8;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
};

// 0x00000001415E69A0
extern const void* g_00000001415E69A0[];

// 0x0000000141DCBDC8
extern char g_0000000141DCBDC8[];

// 0x0000000140E908C0
void sub_0000000140E908C0()
{
    sub_00000001400568B0_Span tSpan;
    tSpan.pData = g_00000001415E69A0;
    tSpan.nCount = 5;
    *(Table_140E908C0*)g_0000000141DCBDC8 = Table_140E908C0(&tSpan);
}
