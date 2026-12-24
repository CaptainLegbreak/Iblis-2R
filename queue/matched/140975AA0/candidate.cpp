struct Unk140975AA0Out
{
    int nValue;                             // 0x00
    int nType;                              // 0x04
};

struct Unk140975AA0
{
    char unk0x00[0x18];
    unsigned char* pData;                   // 0x18
};

// 0x0000000140975AA0
int sub_0000000140975AA0(Unk140975AA0* pThis, Unk140975AA0Out* pOut)
{
    const unsigned char* pData = pThis->pData;
    pOut->nType = 0;
    pOut->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
