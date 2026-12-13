// The LootFilterItemPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D0C570
{
    EnumType_0000000140D0C570(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D0C570();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71438[];   // 0x0000000141F71438
extern const char g_000000014179BD40[];   // 0x000000014179BD40

struct LootFilterItemPanel_0000000140D0C570 : EnumType_0000000140D0C570
{
    LootFilterItemPanel_0000000140D0C570() : EnumType_0000000140D0C570("LootFilterItemPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71438)
    {
        pVtbl = g_000000014179BD40;
    }
    ~LootFilterItemPanel_0000000140D0C570()
    {
        pVtbl = g_000000014179BD40;
    }
};

// 0x0000000140D0C570
EnumType_0000000140D0C570* sub_0000000140D0C570()
{
    static LootFilterItemPanel_0000000140D0C570 s_tType;
    return &s_tType;
}
