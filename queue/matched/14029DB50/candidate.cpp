struct D2Pair14029DB50Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object14029DB50Strc
{
    D2Pair14029DB50Strc tPair;          // 0x00
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20

    D2Object14029DB50Strc();
};

// 0x000000014029DB50
D2Object14029DB50Strc::D2Object14029DB50Strc()
    : tPair(), n10(0), p18(nullptr), p20(nullptr)
{
}
