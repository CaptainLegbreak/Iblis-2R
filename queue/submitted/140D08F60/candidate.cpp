// The LootFilterExportProfileModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D08F60
{
    EnumType_0000000140D08F60(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D08F60();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F713A8[];   // 0x0000000141F713A8
extern const char g_000000014179B1C8[];   // 0x000000014179B1C8

struct LootFilterExportProfileModal_0000000140D08F60 : EnumType_0000000140D08F60
{
    LootFilterExportProfileModal_0000000140D08F60() : EnumType_0000000140D08F60("LootFilterExportProfileModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F713A8)
    {
        pVtbl = g_000000014179B1C8;
    }
    ~LootFilterExportProfileModal_0000000140D08F60()
    {
        pVtbl = g_000000014179B1C8;
    }
};

// 0x0000000140D08F60
EnumType_0000000140D08F60* sub_0000000140D08F60()
{
    static LootFilterExportProfileModal_0000000140D08F60 s_tType;
    return &s_tType;
}
