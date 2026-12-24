struct Value_140977750
{
    unsigned int nValue;   // 0x00
    int nType;             // 0x04
};

struct Reader_140977750
{
    char pad0[0x18];
    const unsigned char* pData;   // 0x18
};

// 0x0000000140977750
int sub_0000000140977750(Reader_140977750* pReader, Value_140977750* pValue)
{
    const unsigned char* pData = pReader->pData;
    pValue->nType = 8;
    pValue->nValue = (((pData[8] << 8 | pData[9]) << 8 | pData[10]) << 8) | pData[11];
    return 0;
}
