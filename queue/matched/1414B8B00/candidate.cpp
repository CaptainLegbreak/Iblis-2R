extern const void* const g_0000000141557AB0;   // 0x0000000141557AB0

struct D2Range141547140Strc
{
    void* pBegin;                       // 0x00
    void* pEnd;                         // 0x08
};

struct D2Object1414B8B00Strc
{
    const void* pVtbl;                  // 0x00
    D2Range141547140Strc tRange;        // 0x08

    D2Object1414B8B00Strc();
};

// 0x00000001414B8B00
D2Object1414B8B00Strc::D2Object1414B8B00Strc()
    : tRange()
{
    pVtbl = &g_0000000141557AB0;
}
