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

// 0x0000000141657250
extern void* g_0000000141657250;

// 0x0000000141F714B0
extern EnumTypeBase g_0000000141F714B0;

// 0x0000000140633920
EnumTypeBase* sub_0000000140633920()
{
    sub_00000001405F5C60(&g_0000000141F714B0, "DurabilityUrgency", 0, nullptr);
    g_0000000141F714B0.pVtbl = &g_0000000141657250;
    return &g_0000000141F714B0;
}
