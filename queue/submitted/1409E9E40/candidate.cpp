struct D2Result1409E9E40Strc
{
    int nValue;                         // 0x00
    int nType;                          // 0x04
};

struct D2Object1409E9E40Strc
{
    char pad0x00[0x18];
    unsigned char* pData;               // 0x18
};

// Reads the big-endian 16-bit value at offset 4 of the data.
// 0x00000001409E9E40
int sub_00000001409E9E40(D2Object1409E9E40Strc* pObject, D2Result1409E9E40Strc* pResult)
{
    unsigned char* pData = pObject->pData;
    pResult->nType = 6;
    pResult->nValue = (pData[4] << 8) | pData[5];
    return 0;
}
