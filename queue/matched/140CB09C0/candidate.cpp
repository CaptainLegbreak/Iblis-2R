struct D2Result140CB09C0Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
    bool b10;                           // 0x10
};

struct D2Object140CB09C0Strc
{
    D2Result140CB09C0Strc Get();
};

// 0x0000000140CB09C0
D2Result140CB09C0Strc D2Object140CB09C0Strc::Get()
{
    D2Result140CB09C0Strc tResult;
    tResult.n0 = 0xB8;
    tResult.n8 = 8;
    tResult.b10 = true;
    return tResult;
}
