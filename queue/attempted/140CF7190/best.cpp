// The HUDPanelHD enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF7190
{
    EnumType_0000000140CF7190(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF7190();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D35B10[];   // 0x0000000141D35B10
extern const char g_0000000141799928[];   // 0x0000000141799928

struct HUDPanelHD_0000000140CF7190 : EnumType_0000000140CF7190
{
    HUDPanelHD_0000000140CF7190() : EnumType_0000000140CF7190("HUDPanelHD", sub_0000000140665A70(g_000000014171DF28), g_0000000141D35B10)
    {
        pVtbl = g_0000000141799928;
    }
    ~HUDPanelHD_0000000140CF7190()
    {
        pVtbl = g_0000000141799928;
    }
};

// 0x0000000140CF7190
EnumType_0000000140CF7190* sub_0000000140CF7190()
{
    static HUDPanelHD_0000000140CF7190 s_tType;
    return &s_tType;
}
