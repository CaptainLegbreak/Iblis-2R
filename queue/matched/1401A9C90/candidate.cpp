// The ScrollOfInifussPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C39720[];   // 0x0000000141C39720
extern const char g_0000000141634B90[];   // 0x0000000141634B90

struct ScrollOfInifussPanel_00000001401A9C90 : EnumType_0000000140122310
{
    ScrollOfInifussPanel_00000001401A9C90() : EnumType_0000000140122310("ScrollOfInifussPanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141C39720)
    {
        pVtbl = g_0000000141634B90;
    }
    ~ScrollOfInifussPanel_00000001401A9C90()
    {
        pVtbl = g_0000000141634B90;
    }
};

// 0x00000001401A9C90
EnumType_0000000140122310* sub_00000001401A9C90()
{
    static ScrollOfInifussPanel_00000001401A9C90 s_tType;
    return &s_tType;
}
