struct Member_000000014088AB30
{
    ~Member_000000014088AB30();   // 0x000000014088AB30
    void* pData;
};

struct Member_0000000140855A40
{
    ~Member_0000000140855A40();   // 0x0000000140855A40
    char aData[0xB0];
};

struct Member_0000000140857140
{
    ~Member_0000000140857140();   // 0x0000000140857140
    char aData[0xE58];
};

// A flag that is cleared when its owner is destroyed.
struct Flag_000000014085F000
{
    ~Flag_000000014085F000() { bSet = false; }
    bool bSet;
};

struct Object_000000014085F000
{
    ~Object_000000014085F000();

    char aHead[0x268];                              // 0x0000
    Flag_000000014085F000 tFlag268;                 // 0x0268
    char aGap269[0x4D8 - 0x269];
    Flag_000000014085F000 tFlag4D8;                 // 0x04D8
    char aGap4D9[0x530 - 0x4D9];
    Member_0000000140857140 tMember530;             // 0x0530
    Member_0000000140855A40 tMember1388;            // 0x1388
    Member_0000000140855A40 tMember1438;            // 0x1438
    char aGap14E8[0x1500 - 0x14E8];
    Member_000000014088AB30 aMembers1500[4];        // 0x1500
};

// 0x000000014085F000
Object_000000014085F000::~Object_000000014085F000()
{
}
