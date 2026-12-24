typedef unsigned long long uint64_t;

struct Entry_1408AF6A0
{
    unsigned int nKey;                        // 0x00
    char unk0x04[0x18 - 0x04];
};

struct Array_1408AF6A0
{
    Entry_1408AF6A0* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x00000001408AF6A0
Entry_1408AF6A0* sub_00000001408AF6A0(Array_1408AF6A0* pArray, const unsigned int* pKey)
{
    Entry_1408AF6A0* pFirst = pArray->pData;
    Entry_1408AF6A0* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408AF6A0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
