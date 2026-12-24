struct D2Data1402DD3C0Strc
{
    char pad0x00[0x3C];
    int n3C;                            // 0x3C
};

struct D2Object140295650Strc
{
    int nType;                          // 0x00
    char pad0x04[0x10 - 0x04];
    D2Data1402DD3C0Strc* pData;         // 0x10
};

// 0x0000000140295650
void sub_0000000140295650(D2Object140295650Strc* pObject, int nValue)
{
    if (pObject && pObject->nType == 3 && pObject->pData)
    {
        pObject->pData->n3C = nValue;
    }
}
