// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C42430[];   // 0x0000000141C42430
extern const char g_0000000141658250[];   // 0x0000000141658250

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("RepeatButtonWidget", ((long long)sub_00000001405F6130("ButtonWidget")), g_0000000141C42430)
    {
        pVtbl = g_0000000141658250;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141658250;
    }
};

// 0x0000000140646EE0
EnumType_0000000140122310* sub_0000000140646EE0()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
