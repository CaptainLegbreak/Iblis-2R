struct D2Inner1409A30F0Strc
{
    char pad0x00[0x38];
    void* p38;                          // 0x38
};

struct D2Source140A15D00Strc
{
    void* p0;                           // 0x00
    char pad0x08[0x20 - 0x08];
    D2Inner1409A30F0Strc* pInner;       // 0x20
};

struct D2Result1409A30F0Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
};

struct D2Object1409A30F0Strc
{
    D2Result1409A30F0Strc Get(D2Source140A15D00Strc* pSource);
};

// 0x00000001409A30F0
D2Result1409A30F0Strc D2Object1409A30F0Strc::Get(D2Source140A15D00Strc* pSource)
{
    D2Result1409A30F0Strc tResult;
    tResult.pFirst = pSource->pInner->p38;
    tResult.pSecond = pSource->p0;
    return tResult;
}
