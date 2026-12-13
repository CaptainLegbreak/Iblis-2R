// The LootFilterRuleDetailsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF10D0
{
    EnumType_0000000140CF10D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF10D0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D35AB0[];   // 0x0000000141D35AB0
extern const char g_00000001417993C8[];   // 0x00000001417993C8

struct LootFilterRuleDetailsPanel_0000000140CF10D0 : EnumType_0000000140CF10D0
{
    LootFilterRuleDetailsPanel_0000000140CF10D0() : EnumType_0000000140CF10D0("LootFilterRuleDetailsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D35AB0)
    {
        pVtbl = g_00000001417993C8;
    }
    ~LootFilterRuleDetailsPanel_0000000140CF10D0()
    {
        pVtbl = g_00000001417993C8;
    }
};

// 0x0000000140CF10D0
EnumType_0000000140CF10D0* sub_0000000140CF10D0()
{
    static LootFilterRuleDetailsPanel_0000000140CF10D0 s_tType;
    return &s_tType;
}
