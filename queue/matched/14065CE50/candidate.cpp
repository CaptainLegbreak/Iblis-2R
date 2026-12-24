// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C43BA0[];   // 0x0000000141C43BA0
extern const char g_000000014165A418[];   // 0x000000014165A418

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("ListWidgetFocusRedirector", ((long long)sub_00000001405F6130("FocusableWidget")), g_0000000141C43BA0)
    {
        pVtbl = g_000000014165A418;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_000000014165A418;
    }
};

// 0x000000014065CE50
EnumType_0000000140122310* sub_000000014065CE50()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
