// The CreditsWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D4F590
{
    EnumType_0000000140D4F590(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D4F590();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141D37C10[];   // 0x0000000141D37C10
extern const char g_000000014179F770[];   // 0x000000014179F770

struct CreditsWidget_0000000140D4F590 : EnumType_0000000140D4F590
{
    CreditsWidget_0000000140D4F590() : EnumType_0000000140D4F590("CreditsWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141D37C10)
    {
        pVtbl = g_000000014179F770;
    }
    ~CreditsWidget_0000000140D4F590()
    {
        pVtbl = g_000000014179F770;
    }
};

// 0x0000000140D4F590
EnumType_0000000140D4F590* sub_0000000140D4F590()
{
    static CreditsWidget_0000000140D4F590 s_tType;
    return &s_tType;
}
