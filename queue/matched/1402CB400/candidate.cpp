#include "D2Assert.h"

struct Range_1402CB400
{
    unsigned int nKey;                      // 0x00
    int nA;                                 // 0x04
    int nB;                                 // 0x08
    int nEnd;                               // 0x0C
};

// The new entry is built in a four-dword buffer (a /GS buffer, as the cookie shows).
union RangeBuffer_1402CB400
{
    Range_1402CB400 tRange;
    unsigned int aWords[4];
};

// The slot an insert opened: where to put the new element.
struct Slot_1402CB720
{
    Range_1402CB400* pFirst;                // 0x00
    Range_1402CB400* pNext;                 // 0x08
    Range_1402CB400* pEnd;                  // 0x10
};

// A vector of ranges sorted by key.
struct RangeList_1402CB400
{
    Range_1402CB400* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

inline Range_1402CB400* LowerBound_1402CB400(Range_1402CB400* pFirst, Range_1402CB400* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Range_1402CB400* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

inline Range_1402CB400* UpperBound_1402CB400(Range_1402CB400* pFirst, Range_1402CB400* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Range_1402CB400* pMid = pFirst + (pLast - pFirst) / 2;
        if (!(nKey < pMid->nKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

Slot_1402CB720* sub_00000001402CB720(RangeList_1402CB400* pList, Slot_1402CB720* pSlot, Range_1402CB400* pWhere);   // 0x00000001402CB720

// Adds the range (key, a, b, start..start+count) unless an entry with the same key, a and b already reaches start;
// returns whether it was added. Entries stay sorted by key.
// 0x00000001402CB400
int sub_00000001402CB400(RangeList_1402CB400* pList, unsigned int nKey, int nA, int nB, int nStart, int nCount)
{
    RangeBuffer_1402CB400 tBuffer;
    Range_1402CB400& tRange = tBuffer.tRange;
    tRange.nKey = nKey;
    tRange.nA = nA;
    tRange.nB = nB;
    tRange.nEnd = nCount + nStart;

    Range_1402CB400* pLower = LowerBound_1402CB400(pList->pData, pList->pData + pList->nSize, nKey);
    Range_1402CB400* pUpper = UpperBound_1402CB400(pList->pData, pList->pData + pList->nSize, nKey);
    for (Range_1402CB400* p = pLower; p != pUpper; ++p)
    {
        D2_ASSERT(p->nKey == nKey);
        if (p->nA == nA && p->nB == nB && p->nEnd >= nStart)
            return 0;
    }
    Slot_1402CB720 tSlot;
    sub_00000001402CB720(pList, &tSlot, pLower);
    if (tSlot.pFirst == tSlot.pNext)
        *tSlot.pNext = tRange;
    else
        *tSlot.pFirst = tRange;
    return 1;
}
