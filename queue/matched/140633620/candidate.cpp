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

// 0x0000000141656FE8
extern void* g_0000000141656FE8;

// 0x0000000141F721D8
extern EnumTypeBase g_0000000141F721D8;

// 0x0000000140633620
EnumTypeBase* sub_0000000140633620()
{
    sub_00000001405F5C60(&g_0000000141F721D8, "PlayerComponentVariant", 0, nullptr);
    g_0000000141F721D8.pVtbl = &g_0000000141656FE8;
    return &g_0000000141F721D8;
}
