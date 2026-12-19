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

    D2Object140956170Strc();   // 0x0000000140956170
};

struct Tail_1409560C0
{
    void* p0;                           // 0x00
    unsigned char b8;                   // 0x08
    char pad09[0x10 - 0x09];
    short n10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    char pad24[0x28 - 0x24];
    short n28;                          // 0x28
    void* p30;                          // 0x30
    bool b38;                           // 0x38

    Tail_1409560C0() : p0(nullptr), b8(15), n10(0), p18(nullptr), n20(0), n28(0), p30(nullptr), b38(false) {}
};

struct Pool_1409560C0
{
    int nCount;                                 // 0x00
    D2Object140956170Strc* pItems;              // 0x08
    void* p10;                                  // 0x10
    bool b18;                                   // 0x18
    void* p20;                                  // 0x20
    void* p28;                                  // 0x28
    D2Object140956170Strc aItems[8];            // 0x30
    Tail_1409560C0 tTail;                       // 0x1B0

    Pool_1409560C0();
};

// 0x00000001409560C0
Pool_1409560C0::Pool_1409560C0()
    : nCount(0), pItems(nullptr), p10(nullptr), b18(false), p20(nullptr), p28(nullptr)
{
    pItems = aItems;
}
