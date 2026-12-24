struct D2Result140977230Strc
{
    int nValue;                         // 0x00
    int nType;                          // 0x04
};

struct D2Object140977230Strc
{
    char pad0x00[0x18];
    unsigned char* pData;               // 0x18
};

// Reads the big-endian 16-bit value at offset 4 of the data.
// 0x0000000140977230
int sub_0000000140977230(D2Object140977230Strc* pObject, D2Result140977230Strc* pResult)
{
    unsigned char* pData = pObject->pData;
    pResult->nType = 6;
    pResult->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
