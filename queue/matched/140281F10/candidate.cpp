#include "D2Assert.h"

struct Range_140281F10
{
    unsigned int nKey;                      // 0x00
    int nA;                                 // 0x04
    int nB;                                 // 0x08
    int nEnd;                               // 0x0C
};

// The new entry is built in a four-dword buffer (a /GS buffer, as the cookie shows).
union RangeBuffer_140281F10
{
    Range_140281F10 tRange;
    unsigned int aWords[4];
};

// The slot an insert opened: where to put the new element.
struct Slot_140282230
{
    Range_140281F10* pFirst;                // 0x00
    Range_140281F10* pNext;                 // 0x08
    Range_140281F10* pEnd;                  // 0x10
};

// A vector of ranges sorted by key.
struct RangeList_140281F10
{
    Range_140281F10* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

inline Range_140281F10* LowerBound_140281F10(Range_140281F10* pFirst, Range_140281F10* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Range_140281F10* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

inline Range_140281F10* UpperBound_140281F10(Range_140281F10* pFirst, Range_140281F10* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Range_140281F10* pMid = pFirst + (pLast - pFirst) / 2;
        if (!(nKey < pMid->nKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

Slot_140282230* InsertGap(RangeList_140281F10* pList, Slot_140282230* pSlot, Range_140281F10* pWhere);   // 0x0000000140282230

// Adds the range (key, a, b, start..start+count) unless an entry with the same key, a and b already reaches start;
// returns whether it was added. Entries stay sorted by key.
// 0x0000000140281F10
int sub_0000000140281F10(RangeList_140281F10* pList, unsigned int nKey, int nA, int nB, int nStart, int nCount)
{
    RangeBuffer_140281F10 tBuffer;
    Range_140281F10& tRange = tBuffer.tRange;
    tRange.nKey = nKey;
    tRange.nA = nA;
    tRange.nB = nB;
    tRange.nEnd = nCount + nStart;

    Range_140281F10* pLower = LowerBound_140281F10(pList->pData, pList->pData + pList->nSize, nKey);
    Range_140281F10* pUpper = UpperBound_140281F10(pList->pData, pList->pData + pList->nSize, nKey);
    for (Range_140281F10* p = pLower; p != pUpper; ++p)
    {
        D2_ASSERT(p->nKey == nKey);
        if (p->nA == nA && p->nB == nB && p->nEnd >= nStart)
            return 0;
    }
    Slot_140282230 tSlot;
    InsertGap(pList, &tSlot, pLower);
    if (tSlot.pFirst == tSlot.pNext)
        *tSlot.pNext = tRange;
    else
        *tSlot.pFirst = tRange;
    return 1;
}
