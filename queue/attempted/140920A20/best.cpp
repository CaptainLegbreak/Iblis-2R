// 0x0000000140920A20  binary search (lower bound) for a string key in a sorted array of 48-byte entries keyed by a
// string view.

#include <cstring>

struct StringView_140920A20
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Entry_140920A20
{
    StringView_140920A20 tKey;      // 0x00
    char aValue[0x20];              // 0x10
};

struct EntryArray_140920A20
{
    Entry_140920A20* pData;         // 0x00
    unsigned long long nCount;      // 0x08
};

static inline int Compare_140920A20(const StringView_140920A20& tLeft, const StringView_140920A20& tRight)
{
    unsigned long long n = tRight.nLength < tLeft.nLength ? tRight.nLength : tLeft.nLength;
    int nResult = n ? memcmp(tLeft.pData, tRight.pData, n) : 0;
    if (nResult == 0)
        nResult = (int)(tLeft.nLength - tRight.nLength);
    return nResult;
}

// 0x0000000140920A20
Entry_140920A20* sub_0000000140920A20(const EntryArray_140920A20* pArray, const StringView_140920A20* pKey)
{
    const char* pKeyData = pKey->pData;
    unsigned long long nKeyLength = pKey->nLength;
    Entry_140920A20* pFirst = pArray->pData;
    Entry_140920A20* pLast = pFirst + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140920A20* pMid = pFirst + (pLast - pFirst) / 2;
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
