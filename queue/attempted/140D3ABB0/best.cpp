// The LogoMenuPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D3ABB0
{
    EnumType_0000000140D3ABB0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D3ABB0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71678[];   // 0x0000000141F71678
extern const char g_000000014179E320[];   // 0x000000014179E320

struct LogoMenuPanel_0000000140D3ABB0 : EnumType_0000000140D3ABB0
{
    LogoMenuPanel_0000000140D3ABB0() : EnumType_0000000140D3ABB0("LogoMenuPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71678)
    {
        pVtbl = g_000000014179E320;
    }
    ~LogoMenuPanel_0000000140D3ABB0()
    {
        pVtbl = g_000000014179E320;
    }
};

// 0x0000000140D3ABB0
EnumType_0000000140D3ABB0* sub_0000000140D3ABB0()
{
    static LogoMenuPanel_0000000140D3ABB0 s_tType;
    return &s_tType;
}
