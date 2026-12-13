// The LootFilterRuleDetailsListItem enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D01FE0
{
    EnumType_0000000140D01FE0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D01FE0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173F878[];   // 0x000000014173F878
extern const char g_0000000141D36320[];   // 0x0000000141D36320
extern const char g_000000014179A8E8[];   // 0x000000014179A8E8

struct LootFilterRuleDetailsListItem_0000000140D01FE0 : EnumType_0000000140D01FE0
{
    LootFilterRuleDetailsListItem_0000000140D01FE0() : EnumType_0000000140D01FE0("LootFilterRuleDetailsListItem", sub_0000000140665A70(g_000000014173F878), g_0000000141D36320)
    {
        pVtbl = g_000000014179A8E8;
    }
    ~LootFilterRuleDetailsListItem_0000000140D01FE0()
    {
        pVtbl = g_000000014179A8E8;
    }
};

// 0x0000000140D01FE0
EnumType_0000000140D01FE0* sub_0000000140D01FE0()
{
    static LootFilterRuleDetailsListItem_0000000140D01FE0 s_tType;
    return &s_tType;
}
