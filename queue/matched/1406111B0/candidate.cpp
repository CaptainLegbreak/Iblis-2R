// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7FE18[];   // 0x0000000141E7FE18
extern const char g_0000000141653210[];   // 0x0000000141653210

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("AutocompleteInputTextBoxWidget", ((long long)sub_00000001405F6130("InputTextBoxWidget")), g_0000000141E7FE18)
    {
        pVtbl = g_0000000141653210;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141653210;
    }
};

// 0x00000001406111B0
EnumType_0000000140122310* sub_00000001406111B0()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
