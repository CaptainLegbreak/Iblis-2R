// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E81EB8[];   // 0x0000000141E81EB8
extern const char g_00000001416A9958[];   // 0x00000001416A9958

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("LootFilterCopyRuleModal", ((long long)sub_00000001405F6130("LootFilterBaseModal")), g_0000000141E81EB8)
    {
        pVtbl = g_00000001416A9958;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_00000001416A9958;
    }
};

// 0x0000000140C501B0
EnumType_0000000140122310* sub_0000000140C501B0()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
