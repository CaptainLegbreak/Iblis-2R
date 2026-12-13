// The LootFilterOptionsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CBAB90
{
    EnumType_0000000140CBAB90(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CBAB90();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F70FB8[];   // 0x0000000141F70FB8
extern const char g_0000000141795320[];   // 0x0000000141795320

struct LootFilterOptionsPanel_0000000140CBAB90 : EnumType_0000000140CBAB90
{
    LootFilterOptionsPanel_0000000140CBAB90() : EnumType_0000000140CBAB90("LootFilterOptionsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F70FB8)
    {
        pVtbl = g_0000000141795320;
    }
    ~LootFilterOptionsPanel_0000000140CBAB90()
    {
        pVtbl = g_0000000141795320;
    }
};

// 0x0000000140CBAB90
EnumType_0000000140CBAB90* sub_0000000140CBAB90()
{
    static LootFilterOptionsPanel_0000000140CBAB90 s_tType;
    return &s_tType;
}
