struct D2Result1409E9C30Strc
{
    int nValue;                         // 0x00
    int nType;                          // 0x04
};

struct D2Object1409E9C30Strc
{
    char pad0x00[0x18];
    unsigned char* pData;               // 0x18
};

// Reads the big-endian 16-bit value at offset 4 of the data.
// 0x00000001409E9C30
int sub_00000001409E9C30(D2Object1409E9C30Strc* pObject, D2Result1409E9C30Strc* pResult)
{
    unsigned char* pData = pObject->pData;
    pResult->nType = 4;
    pResult->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
