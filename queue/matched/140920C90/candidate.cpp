typedef unsigned long long uint64_t;

struct Entry_140920C90
{
    unsigned int nKey;                        // 0x00
    char unk0x04[0x18 - 0x04];
};

struct Array_140920C90
{
    Entry_140920C90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x0000000140920C90
Entry_140920C90* sub_0000000140920C90(Array_140920C90* pArray, const unsigned int* pKey)
{
    Entry_140920C90* pFirst = pArray->pData;
    Entry_140920C90* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140920C90* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
