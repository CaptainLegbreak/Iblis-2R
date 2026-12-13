extern const void* const g_0000000141814BB0;   // 0x0000000141814BB0

struct D2Result14144EAC0Strc
{
    const void* pVtbl;                  // 0x00
    void* pValue;                       // 0x08
};

struct D2Object14144EAC0Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08

    D2Result14144EAC0Strc Get();
};

// 0x000000014144EAC0
D2Result14144EAC0Strc D2Object14144EAC0Strc::Get()
{
    D2Result14144EAC0Strc tResult;
    tResult.pVtbl = &g_0000000141814BB0;
    tResult.pValue = pValue;
    return tResult;
}
