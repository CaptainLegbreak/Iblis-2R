// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct WidgetType
{
    WidgetType(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7FED8[];   // 0x0000000141E7FED8
extern const char g_0000000141658A00[];   // 0x0000000141658A00

struct MonsterHealthPanel_00000001401640B0 : WidgetType
{
    MonsterHealthPanel_00000001401640B0() : WidgetType("TableRowWidget", ((long long)sub_00000001405F6130("Widget")), g_0000000141E7FED8)
    {
        pVtbl = g_0000000141658A00;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141658A00;
    }
};

// 0x000000014064B2C0
WidgetType* sub_000000014064B2C0()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
