struct Unk140A2A6D0Result
{
    char unk0x00[0x20];
};

struct Unk140A2A6D0
{
    char unk0x00[0x48];
    char a48[0x294 - 0x48];                 // 0x48
    unsigned int bFlag0 : 1;                // 0x294 bit 0
    unsigned int bFlag1 : 1;                // 0x294 bit 1
    unsigned int bFlag2 : 1;                // 0x294 bit 2

    Unk140A2A6D0Result Get();
    Unk140A2A6D0Result Build(char* pData, bool bFlag);   // 0x0000000140A5D6A0
};

// 0x0000000140A2A6D0
Unk140A2A6D0Result Unk140A2A6D0::Get()
{
    return Build(a48, bFlag2);
}
