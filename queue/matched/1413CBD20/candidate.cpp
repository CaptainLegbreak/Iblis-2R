extern const void* const g_00000001417287D0;   // 0x00000001417287D0

struct D2Result1413CBD20Strc
{
    const void* pVtbl;                  // 0x00
    bool bValue;                        // 0x08
};

struct D2Object1413CBD20Strc
{
    void* p0;                           // 0x00
    bool bValue;                        // 0x08

    D2Result1413CBD20Strc Get();
};

// 0x00000001413CBD20
D2Result1413CBD20Strc D2Object1413CBD20Strc::Get()
{
    D2Result1413CBD20Strc tResult;
    tResult.pVtbl = &g_00000001417287D0;
    tResult.bValue = bValue;
    return tResult;
}
