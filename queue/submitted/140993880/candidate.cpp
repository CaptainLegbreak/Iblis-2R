struct D2Result140993880Strc
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nValid;                         // 0x08
};

struct D2Object140993880Strc
{
    void* p0;                           // 0x00
    int nX;                             // 0x08
    int nY;                             // 0x0C

    D2Result140993880Strc Get();
};

// 0x0000000140993880
D2Result140993880Strc D2Object140993880Strc::Get()
{
    D2Result140993880Strc tResult;
    tResult.nX = nX;
    tResult.nY = nY;
    tResult.nValid = 1;
    return tResult;
}
