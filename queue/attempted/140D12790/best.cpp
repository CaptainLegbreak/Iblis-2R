// The ShowItemsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D12790
{
    EnumType_0000000140D12790(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D12790();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D36C20[];   // 0x0000000141D36C20
extern const char g_000000014179C458[];   // 0x000000014179C458

struct ShowItemsPanel_0000000140D12790 : EnumType_0000000140D12790
{
    ShowItemsPanel_0000000140D12790() : EnumType_0000000140D12790("ShowItemsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D36C20)
    {
        pVtbl = g_000000014179C458;
    }
    ~ShowItemsPanel_0000000140D12790()
    {
        pVtbl = g_000000014179C458;
    }
};

// 0x0000000140D12790
EnumType_0000000140D12790* sub_0000000140D12790()
{
    static ShowItemsPanel_0000000140D12790 s_tType;
    return &s_tType;
}
