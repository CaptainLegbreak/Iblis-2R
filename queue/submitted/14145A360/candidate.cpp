extern const void* const g_0000000141815410;   // 0x0000000141815410

struct D2Result14145A360Strc
{
    const void* pVtbl;                  // 0x00
    bool bValue;                        // 0x08
};

struct D2Object14145A360Strc
{
    void* p0;                           // 0x00
    bool bValue;                        // 0x08

    D2Result14145A360Strc Get();
};

// 0x000000014145A360
D2Result14145A360Strc D2Object14145A360Strc::Get()
{
    D2Result14145A360Strc tResult;
    tResult.pVtbl = &g_0000000141815410;
    tResult.bValue = bValue;
    return tResult;
}
