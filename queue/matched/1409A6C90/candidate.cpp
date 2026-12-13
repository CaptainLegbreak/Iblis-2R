typedef unsigned long long uint64_t;

struct Entry_1409A6C90
{
    int nKey;                                 // 0x00
    char unk0x04[0x14 - 0x04];
};

struct Array_1409A6C90
{
    Entry_1409A6C90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};

// Binary search: first entry whose key is not below *pKey (end of the array when none).
// 0x00000001409A6C90
Entry_1409A6C90* sub_00000001409A6C90(Array_1409A6C90* pArray, const int* pKey)
{
    Entry_1409A6C90* pFirst = pArray->pData;
    Entry_1409A6C90* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1409A6C90* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
