struct D2Result1409E9AB0Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object1409E9AB0Strc
{
    D2Result1409E9AB0Strc Get();
};

// 0x00000001409E9AB0
D2Result1409E9AB0Strc D2Object1409E9AB0Strc::Get()
{
    D2Result1409E9AB0Strc tResult;
    tResult.n0 = 0x50;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
