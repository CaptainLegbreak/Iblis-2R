struct Value_140978430
{
    unsigned int nValue;   // 0x00
    int nType;             // 0x04
};

struct Reader_140978430
{
    char pad0[0x18];
    const unsigned char* pData;   // 0x18
};

// 0x0000000140978430
int sub_0000000140978430(Reader_140978430* pReader, Value_140978430* pValue)
{
    const unsigned char* pData = pReader->pData;
    pValue->nType = 0xD;
    pValue->nValue = (((pData[8] << 8 | pData[9]) << 8 | pData[10]) << 8) | pData[11];
    return 0;
}
