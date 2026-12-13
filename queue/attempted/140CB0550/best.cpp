// The HUDWarningsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB0550
{
    EnumType_0000000140CB0550(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB0550();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D33820[];   // 0x0000000141D33820
extern const char g_0000000141794180[];   // 0x0000000141794180

struct HUDWarningsPanel_0000000140CB0550 : EnumType_0000000140CB0550
{
    HUDWarningsPanel_0000000140CB0550() : EnumType_0000000140CB0550("HUDWarningsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D33820)
    {
        pVtbl = g_0000000141794180;
    }
    ~HUDWarningsPanel_0000000140CB0550()
    {
        pVtbl = g_0000000141794180;
    }
};

// 0x0000000140CB0550
EnumType_0000000140CB0550* sub_0000000140CB0550()
{
    static HUDWarningsPanel_0000000140CB0550 s_tType;
    return &s_tType;
}
