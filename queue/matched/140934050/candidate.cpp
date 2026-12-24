typedef unsigned long long uint64_t;

struct Entry_140934050
{
    int nKey;                                 // 0x00
    char unk0x04[0x14 - 0x04];
};

struct Array_140934050
{
    Entry_140934050* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x0000000140934050
Entry_140934050* sub_0000000140934050(Array_140934050* pArray, const int* pKey)
{
    Entry_140934050* pFirst = pArray->pData;
    Entry_140934050* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140934050* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
