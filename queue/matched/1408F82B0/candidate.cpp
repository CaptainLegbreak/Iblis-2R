struct Entry_1408F82B0
{
    unsigned int nKey;                      // 0x00
    char pad04[0x5C];
};

struct Array_1408F82B0
{
    Entry_1408F82B0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x00000001408F82B0
Entry_1408F82B0* sub_00000001408F82B0(Array_1408F82B0* pArray, const unsigned int* pKey)
{
    Entry_1408F82B0* pFirst = pArray->pData;
    Entry_1408F82B0* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408F82B0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
