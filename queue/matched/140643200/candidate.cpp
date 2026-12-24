// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct WidgetType
{
    WidgetType(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C41EC0[];   // 0x0000000141C41EC0
extern const char g_0000000141657D78[];   // 0x0000000141657D78

struct MonsterHealthPanel_00000001401640B0 : WidgetType
{
    MonsterHealthPanel_00000001401640B0() : WidgetType("ListItemWidget", ((long long)sub_00000001405F6130("FocusableWidget")), g_0000000141C41EC0)
    {
        pVtbl = g_0000000141657D78;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141657D78;
    }
};

// 0x0000000140643200
WidgetType* sub_0000000140643200()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
