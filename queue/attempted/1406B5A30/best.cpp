// The SliderWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406B5A30
{
    EnumType_00000001406B5A30(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406B5A30();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141D31560[];   // 0x0000000141D31560
extern const char g_0000000141744DD8[];   // 0x0000000141744DD8

struct SliderWidget_00000001406B5A30 : EnumType_00000001406B5A30
{
    SliderWidget_00000001406B5A30() : EnumType_00000001406B5A30("SliderWidget", sub_0000000140665A70(g_00000001417215E0), g_0000000141D31560)
    {
        pVtbl = g_0000000141744DD8;
    }
    ~SliderWidget_00000001406B5A30()
    {
        pVtbl = g_0000000141744DD8;
    }
};

// 0x00000001406B5A30
EnumType_00000001406B5A30* sub_00000001406B5A30()
{
    static SliderWidget_00000001406B5A30 s_tType;
    return &s_tType;
}
