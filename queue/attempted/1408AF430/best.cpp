// 0x00000001408AF430  binary search (lower bound) for a string key in a sorted array of 48-byte entries keyed by a
// string view.

#include <cstring>

struct StringView_1408AF430
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Entry_1408AF430
{
    StringView_1408AF430 tKey;      // 0x00
    char aValue[0x20];              // 0x10
};

struct EntryArray_1408AF430
{
    Entry_1408AF430* pData;         // 0x00
    unsigned long long nCount;      // 0x08
};

static inline int Compare_1408AF430(const StringView_1408AF430& tLeft, const StringView_1408AF430& tRight)
{
    unsigned long long n = tRight.nLength < tLeft.nLength ? tRight.nLength : tLeft.nLength;
    int nResult = n ? memcmp(tLeft.pData, tRight.pData, n) : 0;
    if (nResult == 0)
        nResult = (int)(tLeft.nLength - tRight.nLength);
    return nResult;
}

// 0x00000001408AF430
Entry_1408AF430* sub_00000001408AF430(const EntryArray_1408AF430* pArray, const StringView_1408AF430* pKey)
{
    const char* pKeyData = pKey->pData;
    unsigned long long nKeyLength = pKey->nLength;
    Entry_1408AF430* pFirst = pArray->pData;
    Entry_1408AF430* pLast = pFirst + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408AF430* pMid = pFirst + (pLast - pFirst) / 2;
        unsigned long long nMidLength = pMid->tKey.nLength;
        unsigned long long n = nKeyLength < nMidLength ? nKeyLength : nMidLength;
        int nResult = n ? memcmp(pMid->tKey.pData, pKeyData, n) : 0;
        if (nResult == 0)
            nResult = (int)(nMidLength - nKeyLength);
        if (nResult >= 0)
            pLast = pMid;
        else
            pFirst = pMid + 1;
    }
    return pFirst;
}
