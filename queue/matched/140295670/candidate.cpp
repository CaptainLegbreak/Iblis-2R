struct D2Data1402DD3C0Strc
{
    char pad0x00[0x3C];
    int n3C;                            // 0x3C
    unsigned int dwFlags;               // 0x40
};

struct D2Object140295650Strc
{
    int nType;                          // 0x00
    char pad0x04[0x10 - 0x04];
    D2Data1402DD3C0Strc* pData;         // 0x10
};

// 0x0000000140295650, inlined here
inline void sub_0000000140295650(D2Object140295650Strc* pObject, int nValue)
{
    if (pObject && pObject->nType == 3 && pObject->pData)
    {
        pObject->pData->n3C = nValue;
    }
}

inline unsigned int sub_0000000140295670_GetFlags(D2Object140295650Strc* pObject)
{
    if (!pObject || pObject->nType != 3)
    {
        return 0;
    }
    D2Data1402DD3C0Strc* pData = pObject->pData;
    if (!pData)
    {
        return 0;
    }
    return pData->dwFlags;
}

inline void sub_0000000140295670_SetFlags(D2Object140295650Strc* pObject, unsigned int dwFlags)
{
    if (pObject && pObject->nType == 3 && pObject->pData)
    {
        pObject->pData->dwFlags = dwFlags;
    }
}

// 0x0000000140295670
void sub_0000000140295670(D2Object140295650Strc* pObject, int nValue)
{
    sub_0000000140295650(pObject, nValue);
    if (nValue)
    {
        sub_0000000140295670_SetFlags(pObject, sub_0000000140295670_GetFlags(pObject) | 0x40000);
    }
}
