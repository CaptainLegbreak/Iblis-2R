struct D2Result1402A5FC0Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object1402A5FC0Strc
{
    D2Result1402A5FC0Strc Get();
};

// 0x00000001402A5FC0
D2Result1402A5FC0Strc D2Object1402A5FC0Strc::Get()
{
    D2Result1402A5FC0Strc tResult;
    tResult.n0 = 200;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
