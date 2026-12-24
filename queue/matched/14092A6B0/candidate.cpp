struct D2Object14092A6B0Strc;
struct Result_14092A6B0
{
    unsigned char a0[4];
    unsigned char a4[8];
    unsigned char bC, bD;
    Result_14092A6B0() : a4(), bC(0), bD(0) { for (int i = 0; i < 4; ++i) a0[i] = 0; }
};

struct D2Object14092A6B0Strc
{
    char pad0x00[0x74];
    unsigned char b74;                  // 0x74

    Result_14092A6B0 Get();
};

// 0x000000014092A6B0
Result_14092A6B0 D2Object14092A6B0Strc::Get()
{
    Result_14092A6B0 tResult;
    tResult.bC = b74;
    return tResult;
}
