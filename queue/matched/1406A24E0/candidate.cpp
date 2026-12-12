struct EnumTypeBase
{
    void* pVtbl;
    const char* szName;
    long long nUnk10;
    void* pEntries;
    int nCount;
};

// 0x00000001406655A0
EnumTypeBase* sub_00000001406655A0(EnumTypeBase* pThis, const char* szName, long long nUnk, void* pEntries);

// 0x0000000141744130
extern void* g_0000000141744130;

// 0x0000000142060680
extern EnumTypeBase g_0000000142060680;

// 0x00000001406A24E0
EnumTypeBase* sub_00000001406A24E0()
{
    sub_00000001406655A0(&g_0000000142060680, "LootFilterRuleType", 0, nullptr);
    g_0000000142060680.pVtbl = &g_0000000141744130;
    return &g_0000000142060680;
}
