// The HoradricCubePanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D740[];   // 0x0000000141E7D740
extern const char g_0000000141636618[];   // 0x0000000141636618

struct HoradricCubePanel_00000001401E34E0 : EnumType_0000000140122310
{
    HoradricCubePanel_00000001401E34E0() : EnumType_0000000140122310("HoradricCubePanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141E7D740)
    {
        pVtbl = g_0000000141636618;
    }
    ~HoradricCubePanel_00000001401E34E0()
    {
        pVtbl = g_0000000141636618;
    }
};

// 0x00000001401E34E0
EnumType_0000000140122310* sub_00000001401E34E0()
{
    static HoradricCubePanel_00000001401E34E0 s_tType;
    return &s_tType;
}
