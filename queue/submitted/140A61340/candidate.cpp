// Picks the enabled entry with the highest id not above the object's limit; if none qualifies, the highest enabled id at all.
struct Entry_140A61340
{
    unsigned char nId;                      // 0x00
    char unk0x01[0x27];
};

struct Array_140A61340
{
    unsigned int nCount;                    // 0x00
    char unk0x04[4];
    Entry_140A61340* pEntries;              // 0x08
};

struct Object_140A61340
{
    char unk0x00[0xD1];
    unsigned char nMaxId;                   // 0xD1
    unsigned char abEnabled[0x100];         // 0xD2
};

// 0x0000000140A61340
Entry_140A61340* sub_0000000140A61340(Object_140A61340* pObject, Array_140A61340* pArray)
{
    Entry_140A61340* pBest = 0;
    char nBest = -1;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        Entry_140A61340* pEntry = &pArray->pEntries[i];
        if (pObject->abEnabled[pEntry->nId] && nBest < (char)pEntry->nId && pEntry->nId <= pObject->nMaxId)
        {
            nBest = pEntry->nId;
            pBest = pEntry;
        }
    }
    if (!pBest)
    {
        unsigned int nCount = pArray->nCount;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry_140A61340* pEntry = &pArray->pEntries[i];
            if (pObject->abEnabled[pEntry->nId] && nBest < (char)pEntry->nId)
            {
                nBest = pEntry->nId;
                pBest = pEntry;
            }
        }
    }
    return pBest;
}
