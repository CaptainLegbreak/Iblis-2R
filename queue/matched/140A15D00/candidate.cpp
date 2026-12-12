struct D2Inner140A15D00Strc
{
    char pad0x00[0x38];
    void* p38;                          // 0x38
};

struct D2Source140A15D00Strc
{
    void* p0;                           // 0x00
    char pad0x08[0x20 - 0x08];
    D2Inner140A15D00Strc* pInner;       // 0x20
};

struct D2Result140A15D00Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
};

struct D2Object140A15D00Strc
{
    D2Result140A15D00Strc Get(D2Source140A15D00Strc* pSource);
};

// 0x0000000140A15D00
D2Result140A15D00Strc D2Object140A15D00Strc::Get(D2Source140A15D00Strc* pSource)
{
    D2Result140A15D00Strc tResult;
    tResult.pFirst = pSource->pInner->p38;
    tResult.pSecond = pSource->p0;
    return tResult;
}
