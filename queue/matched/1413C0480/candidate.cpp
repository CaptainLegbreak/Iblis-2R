extern const void* const g_0000000141727F58;   // 0x0000000141727F58

struct D2Result1413C0480Strc
{
    const void* pVtbl;                  // 0x00
    void* pValue;                       // 0x08
};

struct D2Object1413C0480Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08

    D2Result1413C0480Strc Get();
};

// 0x00000001413C0480
D2Result1413C0480Strc D2Object1413C0480Strc::Get()
{
    D2Result1413C0480Strc tResult;
    tResult.pVtbl = &g_0000000141727F58;
    tResult.pValue = pValue;
    return tResult;
}
