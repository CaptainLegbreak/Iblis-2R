struct D2Result140CC6260Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object140CC6260Strc
{
    D2Result140CC6260Strc Get();
};

// 0x0000000140CC6260
D2Result140CC6260Strc D2Object140CC6260Strc::Get()
{
    D2Result140CC6260Strc tResult;
    tResult.n0 = 0x430;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
