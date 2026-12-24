struct D2Result14025E270Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object14025E270Strc
{
    D2Result14025E270Strc Get();
};

// 0x000000014025E270
D2Result14025E270Strc D2Object14025E270Strc::Get()
{
    D2Result14025E270Strc tResult;
    tResult.n0 = 200;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
