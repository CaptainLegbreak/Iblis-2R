// The ScrollViewWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406B1EA0
{
    EnumType_00000001406B1EA0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406B1EA0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141744630[];   // 0x0000000141744630
extern const char g_0000000141D30FF0[];   // 0x0000000141D30FF0
extern const char g_00000001417448F8[];   // 0x00000001417448F8

struct ScrollViewWidget_00000001406B1EA0 : EnumType_00000001406B1EA0
{
    ScrollViewWidget_00000001406B1EA0() : EnumType_00000001406B1EA0("ScrollViewWidget", sub_0000000140665A70(g_0000000141744630), g_0000000141D30FF0)
    {
        pVtbl = g_00000001417448F8;
    }
    ~ScrollViewWidget_00000001406B1EA0()
    {
        pVtbl = g_00000001417448F8;
    }
};

// 0x00000001406B1EA0
EnumType_00000001406B1EA0* sub_00000001406B1EA0()
{
    static ScrollViewWidget_00000001406B1EA0 s_tType;
    return &s_tType;
}
