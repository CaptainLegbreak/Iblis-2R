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

// 0x0000000141743C28
extern void* g_0000000141743C28;

// 0x0000000142060400
extern EnumTypeBase g_0000000142060400;

// 0x00000001406A2DE0
EnumTypeBase* sub_00000001406A2DE0()
{
    sub_00000001406655A0(&g_0000000142060400, "PlayerComponentVariant", 0, nullptr);
    g_0000000142060400.pVtbl = &g_0000000141743C28;
    return &g_0000000142060400;
}
