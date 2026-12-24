struct EnumTypeBase
{
    void* pVtbl;
    const char* szName;
    long long nUnk10;
    void* pEntries;
    int nCount;
};

// 0x00000001405F5C60
EnumTypeBase* sub_00000001405F5C60(EnumTypeBase* pThis, const char* szName, long long nUnk, void* pEntries);

// 0x0000000141657100
extern void* g_0000000141657100;

// 0x0000000141F72640
extern EnumTypeBase g_0000000141F72640;

// 0x0000000140632D20
EnumTypeBase* sub_0000000140632D20()
{
    sub_00000001405F5C60(&g_0000000141F72640, "LootFilterRuleType", 0, nullptr);
    g_0000000141F72640.pVtbl = &g_0000000141657100;
    return &g_0000000141F72640;
}
