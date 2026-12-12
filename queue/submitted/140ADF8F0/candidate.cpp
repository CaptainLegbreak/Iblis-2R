struct D2Data140ADF8F0Strc
{
    char pad0x00[0x08];
    int n8;                             // 0x08
    char pad0x0C[0x14 - 0x0C];
    int n14;                            // 0x14
    char pad0x18[0x60 - 0x18];
    unsigned char aValues[1];           // 0x60
};

struct D2Object140ADF8F0Strc
{
    char pad0x00[0x28];
    int n28;                            // 0x28
    char pad0x2C[0x50 - 0x2C];
    D2Data140ADF8F0Strc* pData;         // 0x50
};

// 0x0000000140ADF8F0
long long sub_0000000140ADF8F0(D2Object140ADF8F0Strc* pObject)
{
    D2Data140ADF8F0Strc* pData = pObject->pData;
    return pData->aValues[pObject->n28 + pData->n8] + pData->n14;
}
