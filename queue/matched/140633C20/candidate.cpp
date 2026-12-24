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

// 0x0000000141656ED0
extern void* g_0000000141656ED0;

// 0x0000000141F73348
extern EnumTypeBase g_0000000141F73348;

// 0x0000000140633C20
EnumTypeBase* sub_0000000140633C20()
{
    sub_00000001405F5C60(&g_0000000141F73348, "SkillSelectCategory", 0, nullptr);
    g_0000000141F73348.pVtbl = &g_0000000141656ED0;
    return &g_0000000141F73348;
}
