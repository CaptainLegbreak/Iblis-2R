struct D2Result140D49FE0Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object140D49FE0Strc
{
    D2Result140D49FE0Strc Get();
};

// 0x0000000140D49FE0
D2Result140D49FE0Strc D2Object140D49FE0Strc::Get()
{
    D2Result140D49FE0Strc tResult;
    tResult.n0 = 0x430;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
