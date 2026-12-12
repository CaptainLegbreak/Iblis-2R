extern const void* const g_00000001415E5AB0;   // 0x00000001415E5AB0

struct D2Range141547140Strc
{
    void* pBegin;                       // 0x00
    void* pEnd;                         // 0x08
};

struct D2Object141547140Strc
{
    const void* pVtbl;                  // 0x00
    D2Range141547140Strc tRange;        // 0x08

    D2Object141547140Strc();
};

// 0x0000000141547140
D2Object141547140Strc::D2Object141547140Strc()
    : tRange()
{
    pVtbl = &g_00000001415E5AB0;
}
