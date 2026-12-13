// The GridImageWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406BD730
{
    EnumType_00000001406BD730(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406BD730();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173E3A0[];   // 0x000000014173E3A0
extern const char g_0000000141D32340[];   // 0x0000000141D32340
extern const char g_0000000141745B90[];   // 0x0000000141745B90

struct GridImageWidget_00000001406BD730 : EnumType_00000001406BD730
{
    GridImageWidget_00000001406BD730() : EnumType_00000001406BD730("GridImageWidget", sub_0000000140665A70(g_000000014173E3A0), g_0000000141D32340)
    {
        pVtbl = g_0000000141745B90;
    }
    ~GridImageWidget_00000001406BD730()
    {
        pVtbl = g_0000000141745B90;
    }
};

// 0x00000001406BD730
EnumType_00000001406BD730* sub_00000001406BD730()
{
    static GridImageWidget_00000001406BD730 s_tType;
    return &s_tType;
}
