// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E81DF8[];   // 0x0000000141E81DF8
extern const char g_00000001416A8D18[];   // 0x00000001416A8D18

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("LootFilterRuleSummaryListItem", ((long long)sub_00000001405F6130("ListItemWidget")), g_0000000141E81DF8)
    {
        pVtbl = g_00000001416A8D18;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_00000001416A8D18;
    }
};

// 0x0000000140C48840
EnumType_0000000140122310* sub_0000000140C48840()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
