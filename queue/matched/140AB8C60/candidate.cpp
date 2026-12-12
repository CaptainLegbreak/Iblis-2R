struct D2Inner140AB8C60Strc
{
    char pad0x00[0x28];
    void* p28;                          // 0x28
    char pad0x30[0x38 - 0x30];
    void* p38;                          // 0x38
};

struct D2Result140AB8C60Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
};

struct D2Object140AB8C60Strc
{
    void* p0;                           // 0x00
    D2Inner140AB8C60Strc* pInner;       // 0x08

    D2Result140AB8C60Strc Get();
};

// 0x0000000140AB8C60
D2Result140AB8C60Strc D2Object140AB8C60Strc::Get()
{
    D2Result140AB8C60Strc tResult;
    tResult.pFirst = pInner->p28;
    tResult.pSecond = pInner->p38;
    return tResult;
}
