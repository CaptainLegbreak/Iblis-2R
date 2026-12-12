struct D2Result14099D2F0Strc
{
    short n0;                           // 0x00
    short n2;                           // 0x02
    short n4;                           // 0x04
    short n6;                           // 0x06
    short n8;                           // 0x08
    short nA;                           // 0x0A
    unsigned char bC;                   // 0x0C
    unsigned char bD;                   // 0x0D
};

struct D2Object14099D2F0Strc
{
    char pad0x00[0x74];
    unsigned char b74;                  // 0x74

    D2Result14099D2F0Strc Get();
};

// 0x000000014099D2F0
D2Result14099D2F0Strc D2Object14099D2F0Strc::Get()
{
    D2Result14099D2F0Strc tResult = {};
    tResult.bC = b74;
    return tResult;
}
