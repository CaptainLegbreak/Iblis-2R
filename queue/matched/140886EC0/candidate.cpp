struct Entry_140886EC0
{
    unsigned int nKey;                      // 0x00
    char pad04[0x5C];
};

struct Array_140886EC0
{
    Entry_140886EC0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x0000000140886EC0
Entry_140886EC0* sub_0000000140886EC0(Array_140886EC0* pArray, const unsigned int* pKey)
{
    Entry_140886EC0* pFirst = pArray->pData;
    Entry_140886EC0* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140886EC0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
