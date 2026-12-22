// Looks up an active entry of the given type whose size is at least nSize and whose key matches; on success fills
// the result with the entry's data, the requested size and fixed kind values.
struct Entry_140FBD770
{
    bool bActive;                    // 0x00
    int nType;                       // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10
};

struct Table_140FBD770
{
    char pad00[0x10];
    Entry_140FBD770* pEntries;       // 0x10
    unsigned int nEntries;           // 0x18
};

struct Result_140FBD770
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10
};

// 0x0000000140FBD770
bool sub_0000000140FBD770(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pThis, nType]() mutable -> bool
    {
        auto& pThis2 = pThis;
        pResult->nSize = 0;
        pResult->nCount = 0;
        pResult->pData = 0;
        pResult->nKind = 0;
        for (unsigned int i = 0; i < pThis2->nEntries; ++i)
        {
            Entry_140FBD770* pEntry = &pThis2->pEntries[i];
            if (pEntry->bActive && nType == pEntry->nType && pEntry->nSize >= nSize && pEntry->nKey == nKey)
            {
                pResult->nSize = nSize;
                pResult->pData = pEntry->pData;
                pResult->nCount = 1;
                pResult->nKind = 5;
                return true;
            }
        }
        return false;
    }();
}
