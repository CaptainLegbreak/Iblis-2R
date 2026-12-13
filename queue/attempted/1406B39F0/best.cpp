// The DismissibleTooltipPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406B39F0
{
    EnumType_00000001406B39F0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406B39F0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141D313B0[];   // 0x0000000141D313B0
extern const char g_0000000141744BE8[];   // 0x0000000141744BE8

struct DismissibleTooltipPanel_00000001406B39F0 : EnumType_00000001406B39F0
{
    DismissibleTooltipPanel_00000001406B39F0() : EnumType_00000001406B39F0("DismissibleTooltipPanel", sub_0000000140665A70(g_000000014171E3B4), g_0000000141D313B0)
    {
        pVtbl = g_0000000141744BE8;
    }
    ~DismissibleTooltipPanel_00000001406B39F0()
    {
        pVtbl = g_0000000141744BE8;
    }
};

// 0x00000001406B39F0
EnumType_00000001406B39F0* sub_00000001406B39F0()
{
    static DismissibleTooltipPanel_00000001406B39F0 s_tType;
    return &s_tType;
}
