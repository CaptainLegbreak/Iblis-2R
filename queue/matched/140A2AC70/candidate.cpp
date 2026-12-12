struct Unk140A2AC70Desc
{
    unsigned int nKind : 2;                 // +0x00 bits 0-1
    unsigned int nLevel : 4;                // +0x00 bits 2-5
    unsigned int nUnused : 26;
    int nValue;                             // +0x04
    void* pData;                            // +0x08
};

struct Unk140A2AC70Source
{
    char unk0x00[0x10];
    Unk140A2AC70Desc tDesc;                        // 0x10
};

struct Unk140A2AC70Out
{
    unsigned char nKind;                    // 0x00
    unsigned char nLevel;                   // 0x01
    char unk0x02[2];
    int nValue;                             // 0x04
    void* pData;                            // 0x08
};

struct Unk140A2AC70
{
    void GetDesc(const Unk140A2AC70Source* pSource, Unk140A2AC70Out* pOut);
};

// 0x0000000140A2AC70
void Unk140A2AC70::GetDesc(const Unk140A2AC70Source* pSource, Unk140A2AC70Out* pOut)
{
    pOut->nKind = pSource->tDesc.nKind;
    pOut->nLevel = pSource->tDesc.nLevel;
    pOut->nValue = pSource->tDesc.nValue;
    pOut->pData = pSource->tDesc.pData;
}
