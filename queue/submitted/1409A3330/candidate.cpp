struct sub_00000001409A3330_Unit
{
    char pad0x00[0x6C];
    unsigned char nId;                      // 0x6C
};

struct sub_00000001409A3330_Result
{
    int nType;                              // 0x00
    unsigned char aIds[8] = {};             // 0x04
    unsigned char nExtra = 0;               // 0x0C
    unsigned char nUnk0D = 0;               // 0x0D
};

struct sub_00000001409A3330_Group
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    sub_00000001409A3330_Unit* pFirst;      // 0x10
    sub_00000001409A3330_Unit* pSecond;     // 0x18
    sub_00000001409A3330_Unit* pThird;      // 0x20

    sub_00000001409A3330_Result GetIds();
};

// 0x00000001409A3330
sub_00000001409A3330_Result sub_00000001409A3330_Group::GetIds()
{
    sub_00000001409A3330_Result tResult;
    tResult.nType = 2;
    tResult.aIds[0] = pFirst->nId;
    tResult.aIds[1] = pSecond->nId;
    tResult.nExtra = pThird->nId;
    return tResult;
}
