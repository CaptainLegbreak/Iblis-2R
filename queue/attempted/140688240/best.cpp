// The ScrollControllerWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140688240
{
    EnumType_0000000140688240(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140688240();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141D2EE90[];   // 0x0000000141D2EE90
extern const char g_00000001417405E8[];   // 0x00000001417405E8

struct ScrollControllerWidget_0000000140688240 : EnumType_0000000140688240
{
    ScrollControllerWidget_0000000140688240() : EnumType_0000000140688240("ScrollControllerWidget", sub_0000000140665A70(g_00000001417215E0), g_0000000141D2EE90)
    {
        pVtbl = g_00000001417405E8;
    }
    ~ScrollControllerWidget_0000000140688240()
    {
        pVtbl = g_00000001417405E8;
    }
};

// 0x0000000140688240
EnumType_0000000140688240* sub_0000000140688240()
{
    static ScrollControllerWidget_0000000140688240 s_tType;
    return &s_tType;
}
