struct D2Pair140956170Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object140956170Strc
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    D2Pair140956170Strc tPair;          // 0x20

    D2Object140956170Strc();
};

// 0x0000000140956170
D2Object140956170Strc::D2Object140956170Strc()
    : p0(nullptr), b8(15), n10(0), p18(nullptr), tPair()
{
}
