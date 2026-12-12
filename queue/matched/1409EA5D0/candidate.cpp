struct Value_1409EA5D0
{
    unsigned int nValue;   // 0x00
    int nType;             // 0x04
};

struct Reader_1409EA5D0
{
    char pad0[0x18];
    const unsigned char* pData;   // 0x18
};

// 0x00000001409EA5D0
int sub_00000001409EA5D0(Reader_1409EA5D0* pReader, Value_1409EA5D0* pValue)
{
    const unsigned char* pData = pReader->pData;
    pValue->nType = 0xA;
    pValue->nValue = (((pData[8] << 8 | pData[9]) << 8 | pData[10]) << 8) | pData[11];
    return 0;
}
