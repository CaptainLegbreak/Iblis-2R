struct D2Result14097C070Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object14097C070Strc
{
    D2Result14097C070Strc Get();
};

// 0x000000014097C070
D2Result14097C070Strc D2Object14097C070Strc::Get()
{
    D2Result14097C070Strc tResult;
    tResult.n0 = 0x90;
    tResult.n8 = 0x10;
    tResult.b10 = true;
    return tResult;
}
