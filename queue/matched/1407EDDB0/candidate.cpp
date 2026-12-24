struct Member_0000000140819790
{
    ~Member_0000000140819790();   // 0x0000000140819790
    void* pData;
};

struct Member_00000001407E4890
{
    ~Member_00000001407E4890();   // 0x00000001407E4890
    char aData[0xB0];
};

struct Member_00000001407E5F90
{
    ~Member_00000001407E5F90();   // 0x00000001407E5F90
    char aData[0xE58];
};

// A flag that is cleared when its owner is destroyed.
struct Flag_00000001407EDDB0
{
    ~Flag_00000001407EDDB0() { bSet = false; }
    bool bSet;
};

struct Object_00000001407EDDB0
{
    ~Object_00000001407EDDB0();

    char aHead[0x268];                              // 0x0000
    Flag_00000001407EDDB0 tFlag268;                 // 0x0268
    char aGap269[0x4D8 - 0x269];
    Flag_00000001407EDDB0 tFlag4D8;                 // 0x04D8
    char aGap4D9[0x530 - 0x4D9];
    Member_00000001407E5F90 tMember530;             // 0x0530
    Member_00000001407E4890 tMember1388;            // 0x1388
    Member_00000001407E4890 tMember1438;            // 0x1438
    char aGap14E8[0x1500 - 0x14E8];
    Member_0000000140819790 aMembers1500[4];        // 0x1500
};

// 0x00000001407EDDB0
Object_00000001407EDDB0::~Object_00000001407EDDB0()
{
}
