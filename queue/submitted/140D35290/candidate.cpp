// The KoreaComplianceSplashPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D35290
{
    EnumType_0000000140D35290(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D35290();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F715E8[];   // 0x0000000141F715E8
extern const char g_000000014179DC60[];   // 0x000000014179DC60

struct KoreaComplianceSplashPanel_0000000140D35290 : EnumType_0000000140D35290
{
    KoreaComplianceSplashPanel_0000000140D35290() : EnumType_0000000140D35290("KoreaComplianceSplashPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F715E8)
    {
        pVtbl = g_000000014179DC60;
    }
    ~KoreaComplianceSplashPanel_0000000140D35290()
    {
        pVtbl = g_000000014179DC60;
    }
};

// 0x0000000140D35290
EnumType_0000000140D35290* sub_0000000140D35290()
{
    static KoreaComplianceSplashPanel_0000000140D35290 s_tType;
    return &s_tType;
}
