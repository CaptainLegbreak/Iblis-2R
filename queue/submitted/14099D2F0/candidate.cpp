struct D2Object14099D2F0Strc;
struct Result_14099D2F0
{
    unsigned char a0[4];
    unsigned char a4[8];
    unsigned char bC, bD;
    Result_14099D2F0() : a4(), bC(0), bD(0) { for (int i = 0; i < 4; ++i) a0[i] = 0; }
};

struct D2Object14099D2F0Strc
{
    char pad0x00[0x74];
    unsigned char b74;                  // 0x74

    Result_14099D2F0 Get();
};

// 0x000000014099D2F0
Result_14099D2F0 D2Object14099D2F0Strc::Get()
{
    Result_14099D2F0 tResult;
    tResult.bC = b74;
    return tResult;
}
