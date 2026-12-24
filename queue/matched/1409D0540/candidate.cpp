struct Unk140A43230Desc
{
    unsigned int nKind : 2;                 // +0x00 bits 0-1
    unsigned int nLevel : 4;                // +0x00 bits 2-5
    unsigned int nUnused : 26;
    int nValue;                             // +0x04
    void* pData;                            // +0x08
};

struct Unk1409D0540Source
{
    char unk0x00[0x30];
    Unk140A43230Desc tDesc;                        // 0x30
};

struct Unk1409D0540Out
{
    unsigned char nKind;                    // 0x00
    unsigned char nLevel;                   // 0x01
    char unk0x02[2];
    int nValue;                             // 0x04
    void* pData;                            // 0x08
};

struct Unk1409D0540
{
    void GetDesc(const Unk1409D0540Source* pSource, Unk1409D0540Out* pOut);
};

// 0x00000001409D0540
void Unk1409D0540::GetDesc(const Unk1409D0540Source* pSource, Unk1409D0540Out* pOut)
{
    pOut->nKind = pSource->tDesc.nKind;
    pOut->nLevel = pSource->tDesc.nLevel;
    pOut->nValue = pSource->tDesc.nValue;
    pOut->pData = pSource->tDesc.pData;
}
