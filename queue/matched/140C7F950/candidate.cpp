// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C470A0[];   // 0x0000000141C470A0
extern const char g_00000001416AD268[];   // 0x00000001416AD268

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("RuleDetailsListItemContainer", ((long long)sub_00000001405F6130("ListItemWidget")), g_0000000141C470A0)
    {
        pVtbl = g_00000001416AD268;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_00000001416AD268;
    }
};

// 0x0000000140C7F950
EnumType_0000000140122310* sub_0000000140C7F950()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
