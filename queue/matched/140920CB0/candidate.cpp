struct D2Result140920CB0Strc
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nValid;                         // 0x08
};

struct D2Object140920CB0Strc
{
    void* p0;                           // 0x00
    int nX;                             // 0x08
    int nY;                             // 0x0C

    D2Result140920CB0Strc Get();
};

// 0x0000000140920CB0
D2Result140920CB0Strc D2Object140920CB0Strc::Get()
{
    D2Result140920CB0Strc tResult;
    tResult.nX = nX;
    tResult.nY = nY;
    tResult.nValid = 1;
    return tResult;
}
