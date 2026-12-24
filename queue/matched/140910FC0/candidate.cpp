struct sub_0000000140910FC0_Unit
{
    char pad0x00[0x6C];
    unsigned char nId;                      // 0x6C
};

struct sub_0000000140910FC0_Result
{
    int nType;                              // 0x00
    unsigned char aIds[8] = {};             // 0x04
    unsigned char nExtra = 0;               // 0x0C
    unsigned char nUnk0D = 0;               // 0x0D
};

struct sub_0000000140910FC0_Group
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    sub_0000000140910FC0_Unit* pFirst;      // 0x10
    sub_0000000140910FC0_Unit* pSecond;     // 0x18
    sub_0000000140910FC0_Unit* pExtra;      // 0x20
    sub_0000000140910FC0_Unit* pThird;      // 0x28

    sub_0000000140910FC0_Result GetIds();
};

// 0x0000000140910FC0
sub_0000000140910FC0_Result sub_0000000140910FC0_Group::GetIds()
{
    sub_0000000140910FC0_Result tResult;
    tResult.nType = 2;
    tResult.aIds[0] = pFirst->nId;
    tResult.aIds[1] = pSecond->nId;
    if (pThird)
    {
        tResult.nType = 3;
        tResult.aIds[2] = pThird->nId;
    }
    tResult.nExtra = pExtra->nId;
    return tResult;
}
