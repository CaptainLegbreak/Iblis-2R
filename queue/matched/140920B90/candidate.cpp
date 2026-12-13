typedef unsigned long long uint64_t;

struct Entry_140920B90
{
    uint64_t nKey;                          // 0x00
    char unk0x08[0x18 - 0x08];
};

struct Array_140920B90
{
    Entry_140920B90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x0000000140920B90
Entry_140920B90* sub_0000000140920B90(Array_140920B90* pArray, const uint64_t* pKey)
{
    Entry_140920B90* pFirst = pArray->pData;
    Entry_140920B90* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140920B90* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
