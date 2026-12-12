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

// 0x0000000141743AD8
extern void* g_0000000141743AD8;

// 0x00000001420616E0
extern EnumTypeBase g_00000001420616E0;

// 0x00000001406A33E0
EnumTypeBase* sub_00000001406A33E0()
{
    sub_00000001406655A0(&g_00000001420616E0, "SkillSelectCategory", 0, nullptr);
    g_00000001420616E0.pVtbl = &g_0000000141743AD8;
    return &g_00000001420616E0;
}
