// The LevelNamePanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D06790
{
    EnumType_0000000140D06790(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D06790();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D365F0[];   // 0x0000000141D365F0
extern const char g_000000014179AF20[];   // 0x000000014179AF20

struct LevelNamePanel_0000000140D06790 : EnumType_0000000140D06790
{
    LevelNamePanel_0000000140D06790() : EnumType_0000000140D06790("LevelNamePanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D365F0)
    {
        pVtbl = g_000000014179AF20;
    }
    ~LevelNamePanel_0000000140D06790()
    {
        pVtbl = g_000000014179AF20;
    }
};

// 0x0000000140D06790
EnumType_0000000140D06790* sub_0000000140D06790()
{
    static LevelNamePanel_0000000140D06790 s_tType;
    return &s_tType;
}
