struct Unk140975F80Out
{
    int nValue;                             // 0x00
    int nType;                              // 0x04
};

struct Unk140975F80
{
    char unk0x00[0x18];
    unsigned char* pData;                   // 0x18
};

// 0x0000000140975F80
int sub_0000000140975F80(Unk140975F80* pThis, Unk140975F80Out* pOut)
{
    const unsigned char* pData = pThis->pData;
    pOut->nType = 2;
    pOut->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
