struct Unk1409E86B0Out
{
    int nValue;                             // 0x00
    int nType;                              // 0x04
};

struct Unk1409E86B0
{
    char unk0x00[0x18];
    unsigned char* pData;                   // 0x18
};

// 0x00000001409E86B0
int sub_00000001409E86B0(Unk1409E86B0* pThis, Unk1409E86B0Out* pOut)
{
    const unsigned char* pData = pThis->pData;
    pOut->nType = 0;
    pOut->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
