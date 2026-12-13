struct D2Result140D33820Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object140D33820Strc
{
    D2Result140D33820Strc Get();
};

// 0x0000000140D33820
D2Result140D33820Strc D2Object140D33820Strc::Get()
{
    D2Result140D33820Strc tResult;
    tResult.n0 = 0xB8;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
