// Fills in a summary of the device: its two handles, and the two optional children's handles when present.
struct Summary_0000000140A168F0
{
    void* pFirst;   // 0x00
    void* pSecond;   // 0x08
    void* pThird;   // 0x10
    void* pFourth;   // 0x18
    void* aRest[8];   // 0x20
};

struct ChildA_0000000140A168F0
{
    char unk0x00[0x70];
    void* pHandle;   // 0x70
};

struct ChildB_0000000140A168F0
{
    char unk0x00[0x28];
    void* pHandle;   // 0x28
};

struct Device_0000000140A168F0
{
    char unk0x000[0x128];
    ChildA_0000000140A168F0* pChildA;   // 0x128
    char unk0x130[0x28];
    ChildB_0000000140A168F0* pChildB;   // 0x158
    char unk0x160[0x180];
    void* pSecond;   // 0x2E0
    char unk0x2E8[0x38];
    void* pFirst;   // 0x320

    Summary_0000000140A168F0 GetSummary();
};

// 0x0000000140A168F0
Summary_0000000140A168F0 Device_0000000140A168F0::GetSummary()
{
    Summary_0000000140A168F0 tSummary = {};
    tSummary.pFirst = pFirst;
    tSummary.pSecond = pSecond;
    if (pChildA)
    {
        tSummary.pThird = pChildA->pHandle;
    }
    if (pChildB)
    {
        tSummary.pFourth = pChildB->pHandle;
    }
    return tSummary;
}
