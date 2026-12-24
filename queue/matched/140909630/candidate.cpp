struct D2Result140909630Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object140909630Strc
{
    D2Result140909630Strc Get();
};

// 0x0000000140909630
D2Result140909630Strc D2Object140909630Strc::Get()
{
    D2Result140909630Strc tResult;
    tResult.n0 = 0x90;
    tResult.n8 = 0x10;
    tResult.b10 = true;
    return tResult;
}
