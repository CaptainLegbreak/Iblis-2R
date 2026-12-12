struct D2Data1402DD3C0Strc
{
    char pad0x00[0x3C];
    int n3C;                            // 0x3C
};

struct D2Object1402DD3C0Strc
{
    int nType;                          // 0x00
    char pad0x04[0x10 - 0x04];
    D2Data1402DD3C0Strc* pData;         // 0x10
};

// 0x00000001402DD3C0
void sub_00000001402DD3C0(D2Object1402DD3C0Strc* pObject, int nValue)
{
    if (pObject && pObject->nType == 3 && pObject->pData)
    {
        pObject->pData->n3C = nValue;
    }
}
