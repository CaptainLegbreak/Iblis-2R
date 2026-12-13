// The AdvancedStatsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D02B40
{
    EnumType_0000000140D02B40(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D02B40();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D363B0[];   // 0x0000000141D363B0
extern const char g_000000014179AA48[];   // 0x000000014179AA48

struct AdvancedStatsPanel_0000000140D02B40 : EnumType_0000000140D02B40
{
    AdvancedStatsPanel_0000000140D02B40() : EnumType_0000000140D02B40("AdvancedStatsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D363B0)
    {
        pVtbl = g_000000014179AA48;
    }
    ~AdvancedStatsPanel_0000000140D02B40()
    {
        pVtbl = g_000000014179AA48;
    }
};

// 0x0000000140D02B40
EnumType_0000000140D02B40* sub_0000000140D02B40()
{
    static AdvancedStatsPanel_0000000140D02B40 s_tType;
    return &s_tType;
}
