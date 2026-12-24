struct D2Pair140255E30Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object140255E30Strc
{
    D2Pair140255E30Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    D2Object140255E30Strc();
};

// 0x0000000140255E30
D2Object140255E30Strc::D2Object140255E30Strc()
    : tPair(), n10(0), p18(nullptr), p20(nullptr)
{
}
