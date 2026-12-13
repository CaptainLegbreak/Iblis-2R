// The LootFilterRuleSummaryListItem enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC3930
{
    EnumType_0000000140CC3930(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC3930();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173F878[];   // 0x000000014173F878
extern const char g_0000000141F710A8[];   // 0x0000000141F710A8
extern const char g_0000000141796148[];   // 0x0000000141796148

struct LootFilterRuleSummaryListItem_0000000140CC3930 : EnumType_0000000140CC3930
{
    LootFilterRuleSummaryListItem_0000000140CC3930() : EnumType_0000000140CC3930("LootFilterRuleSummaryListItem", sub_0000000140665A70(g_000000014173F878), g_0000000141F710A8)
    {
        pVtbl = g_0000000141796148;
    }
    ~LootFilterRuleSummaryListItem_0000000140CC3930()
    {
        pVtbl = g_0000000141796148;
    }
};

// 0x0000000140CC3930
EnumType_0000000140CC3930* sub_0000000140CC3930()
{
    static LootFilterRuleSummaryListItem_0000000140CC3930 s_tType;
    return &s_tType;
}
