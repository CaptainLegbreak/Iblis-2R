// The MiniMenuPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CCA8B0
{
    EnumType_0000000140CCA8B0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CCA8B0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D346D0[];   // 0x0000000141D346D0
extern const char g_0000000141796BF8[];   // 0x0000000141796BF8

struct MiniMenuPanel_0000000140CCA8B0 : EnumType_0000000140CCA8B0
{
    MiniMenuPanel_0000000140CCA8B0() : EnumType_0000000140CCA8B0("MiniMenuPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D346D0)
    {
        pVtbl = g_0000000141796BF8;
    }
    ~MiniMenuPanel_0000000140CCA8B0()
    {
        pVtbl = g_0000000141796BF8;
    }
};

// 0x0000000140CCA8B0
EnumType_0000000140CCA8B0* sub_0000000140CCA8B0()
{
    static MiniMenuPanel_0000000140CCA8B0 s_tType;
    return &s_tType;
}
