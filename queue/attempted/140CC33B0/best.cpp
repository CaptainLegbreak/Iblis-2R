// The ChronicleRewardsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC33B0
{
    EnumType_0000000140CC33B0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC33B0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417938D0[];   // 0x00000001417938D0
extern const char g_0000000141F71078[];   // 0x0000000141F71078
extern const char g_0000000141795E98[];   // 0x0000000141795E98

struct ChronicleRewardsPanel_0000000140CC33B0 : EnumType_0000000140CC33B0
{
    ChronicleRewardsPanel_0000000140CC33B0() : EnumType_0000000140CC33B0("ChronicleRewardsPanel", sub_0000000140665A70(g_00000001417938D0), g_0000000141F71078)
    {
        pVtbl = g_0000000141795E98;
    }
    ~ChronicleRewardsPanel_0000000140CC33B0()
    {
        pVtbl = g_0000000141795E98;
    }
};

// 0x0000000140CC33B0
EnumType_0000000140CC33B0* sub_0000000140CC33B0()
{
    static ChronicleRewardsPanel_0000000140CC33B0 s_tType;
    return &s_tType;
}
