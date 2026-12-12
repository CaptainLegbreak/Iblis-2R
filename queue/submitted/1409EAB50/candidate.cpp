struct Value_1409EAB50
{
    unsigned int nValue;   // 0x00
    int nType;             // 0x04
};

struct Reader_1409EAB50
{
    char pad0[0x18];
    const unsigned char* pData;   // 0x18
};

// 0x00000001409EAB50
int sub_00000001409EAB50(Reader_1409EAB50* pReader, Value_1409EAB50* pValue)
{
    const unsigned char* pData = pReader->pData;
    pValue->nType = 0xC;
    pValue->nValue = (((pData[8] << 8 | pData[9]) << 8 | pData[10]) << 8) | pData[11];
    return 0;
}
