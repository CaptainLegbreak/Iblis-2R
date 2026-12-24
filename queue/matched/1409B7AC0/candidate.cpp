struct Unk1409B7AC0Result
{
    char unk0x00[0x20];
};

struct Unk1409B7AC0
{
    char unk0x00[0x48];
    char a48[0x294 - 0x48];                 // 0x48
    unsigned int bFlag0 : 1;                // 0x294 bit 0
    unsigned int bFlag1 : 1;                // 0x294 bit 1
    unsigned int bFlag2 : 1;                // 0x294 bit 2

    Unk1409B7AC0Result Get();
    Unk1409B7AC0Result Build(char* pData, bool bFlag);   // 0x00000001409EA9B0
};

// 0x00000001409B7AC0
Unk1409B7AC0Result Unk1409B7AC0::Get()
{
    return Build(a48, bFlag2);
}
