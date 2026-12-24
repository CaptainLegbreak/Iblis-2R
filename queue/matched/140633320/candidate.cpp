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

// 0x00000001416573A0
extern void* g_00000001416573A0;

// 0x0000000141F71238
extern EnumTypeBase g_0000000141F71238;

// 0x0000000140633320
EnumTypeBase* sub_0000000140633320()
{
    sub_00000001405F5C60(&g_0000000141F71238, "UI", 0, nullptr);
    g_0000000141F71238.pVtbl = &g_00000001416573A0;
    return &g_0000000141F71238;
}
