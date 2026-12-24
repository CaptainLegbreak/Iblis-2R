struct Value_1409779C0
{
    unsigned int nValue;   // 0x00
    int nType;             // 0x04
};

struct Reader_1409779C0
{
    char pad0[0x18];
    const unsigned char* pData;   // 0x18
};

// 0x00000001409779C0
int sub_00000001409779C0(Reader_1409779C0* pReader, Value_1409779C0* pValue)
{
    const unsigned char* pData = pReader->pData;
    pValue->nType = 0xA;
    pValue->nValue = (((pData[8] << 8 | pData[9]) << 8 | pData[10]) << 8) | pData[11];
    return 0;
}
