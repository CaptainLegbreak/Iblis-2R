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

// 0x0000000141743E58
extern void* g_0000000141743E58;

// 0x0000000142061300
extern EnumTypeBase g_0000000142061300;

// 0x00000001406A30E0
EnumTypeBase* sub_00000001406A30E0()
{
    sub_00000001406655A0(&g_0000000142061300, "DurabilityUrgency", 0, nullptr);
    g_0000000142061300.pVtbl = &g_0000000141743E58;
    return &g_0000000142061300;
}
