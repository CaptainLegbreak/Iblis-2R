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

// 0x0000000141657410
extern void* g_0000000141657410;

// 0x0000000141F72240
extern EnumTypeBase g_0000000141F72240;

// 0x0000000140633020
EnumTypeBase* sub_0000000140633020()
{
    sub_00000001405F5C60(&g_0000000141F72240, "ControllerInputIcon", 0, nullptr);
    g_0000000141F72240.pVtbl = &g_0000000141657410;
    return &g_0000000141F72240;
}
