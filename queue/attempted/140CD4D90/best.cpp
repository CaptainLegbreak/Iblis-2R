// The LootFilterRuleDetailsRecyclingList enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CD4D90
{
    EnumType_0000000140CD4D90(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CD4D90();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173D208[];   // 0x000000014173D208
extern const char g_0000000141D34DF0[];   // 0x0000000141D34DF0
extern const char g_00000001417976B0[];   // 0x00000001417976B0

struct LootFilterRuleDetailsRecyclingList_0000000140CD4D90 : EnumType_0000000140CD4D90
{
    LootFilterRuleDetailsRecyclingList_0000000140CD4D90() : EnumType_0000000140CD4D90("LootFilterRuleDetailsRecyclingList", sub_0000000140665A70(g_000000014173D208), g_0000000141D34DF0)
    {
        pVtbl = g_00000001417976B0;
    }
    ~LootFilterRuleDetailsRecyclingList_0000000140CD4D90()
    {
        pVtbl = g_00000001417976B0;
    }
};

// 0x0000000140CD4D90
EnumType_0000000140CD4D90* sub_0000000140CD4D90()
{
    static LootFilterRuleDetailsRecyclingList_0000000140CD4D90 s_tType;
    return &s_tType;
}
