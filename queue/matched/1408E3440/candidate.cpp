struct D2Pair1408E3440Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object1408E3440Strc
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    D2Pair1408E3440Strc tPair;          // 0x20

    D2Object1408E3440Strc();
};

// 0x00000001408E3440
D2Object1408E3440Strc::D2Object1408E3440Strc()
    : p0(nullptr), b8(15), n10(0), p18(nullptr), tPair()
{
}
