typedef unsigned long long uint64_t;

struct Entry_1408AF5A0
{
    uint64_t nKey;                          // 0x00
    char unk0x08[0x18 - 0x08];
};

struct Array_1408AF5A0
{
    Entry_1408AF5A0* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x00000001408AF5A0
Entry_1408AF5A0* sub_00000001408AF5A0(Array_1408AF5A0* pArray, const uint64_t* pKey)
{
    Entry_1408AF5A0* pFirst = pArray->pData;
    Entry_1408AF5A0* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408AF5A0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
