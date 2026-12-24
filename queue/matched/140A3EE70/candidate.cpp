struct D2Inner140A3EE70Strc
{
    char pad0x00[0x28];
    void* p28;                          // 0x28
    char pad0x30[0x38 - 0x30];
    void* p38;                          // 0x38
};

struct D2Result140A3EE70Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
};

struct D2Object140A3EE70Strc
{
    void* p0;                           // 0x00
    D2Inner140A3EE70Strc* pInner;       // 0x08

    D2Result140A3EE70Strc Get();
};

// 0x0000000140A3EE70
D2Result140A3EE70Strc D2Object140A3EE70Strc::Get()
{
    D2Result140A3EE70Strc tResult;
    tResult.pFirst = pInner->p28;
    tResult.pSecond = pInner->p38;
    return tResult;
}
