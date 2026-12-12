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

// 0x0000000141743FE0
extern void* g_0000000141743FE0;

// 0x00000001420625B0
extern EnumTypeBase g_00000001420625B0;

// 0x00000001406A2AE0
EnumTypeBase* sub_00000001406A2AE0()
{
    sub_00000001406655A0(&g_00000001420625B0, "UI", 0, nullptr);
    g_00000001420625B0.pVtbl = &g_0000000141743FE0;
    return &g_00000001420625B0;
}
