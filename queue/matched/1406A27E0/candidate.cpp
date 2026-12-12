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

// 0x0000000141743F70
extern void* g_0000000141743F70;

// 0x0000000142061780
extern EnumTypeBase g_0000000142061780;

// 0x00000001406A27E0
EnumTypeBase* sub_00000001406A27E0()
{
    sub_00000001406655A0(&g_0000000142061780, "ControllerInputIcon", 0, nullptr);
    g_0000000142061780.pVtbl = &g_0000000141743F70;
    return &g_0000000142061780;
}
