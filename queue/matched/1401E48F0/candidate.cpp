// The VendorPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001401E48F0
{
    EnumType_00000001401E48F0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001401E48F0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D287D0[];   // 0x0000000141D287D0
extern const char g_0000000141720898[];   // 0x0000000141720898

struct VendorPanel_00000001401E48F0 : EnumType_00000001401E48F0
{
    VendorPanel_00000001401E48F0() : EnumType_00000001401E48F0("VendorPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D287D0)
    {
        pVtbl = g_0000000141720898;
    }
    ~VendorPanel_00000001401E48F0()
    {
        pVtbl = g_0000000141720898;
    }
};

// 0x00000001401E48F0
EnumType_00000001401E48F0* sub_00000001401E48F0()
{
    static VendorPanel_00000001401E48F0 s_tType;
    return &s_tType;
}
