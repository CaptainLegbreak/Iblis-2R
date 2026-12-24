// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct WidgetType
{
    WidgetType(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C3FC70[];   // 0x0000000141C3FC70
extern const char g_0000000141653960[];   // 0x0000000141653960

struct MonsterHealthPanel_00000001401640B0 : WidgetType
{
    MonsterHealthPanel_00000001401640B0() : WidgetType("ScrollControllerWidget", ((long long)sub_00000001405F6130("FocusableWidget")), g_0000000141C3FC70)
    {
        pVtbl = g_0000000141653960;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141653960;
    }
};

// 0x0000000140618850
WidgetType* sub_0000000140618850()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
