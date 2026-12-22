extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>

typedef int (*Compare_141436020)(void* pContext, const void* pKey, const void* pElement);

// Returns the index of the last element equal to pKey, or the complement of the insertion point when none is.
static __forceinline int Search_141436020(char* pBase, int nCount, int nSize, Compare_141436020 pfnCompare, void* pContext, const void* pKey)
{
    int nLow = 0;
    bool bFound = false;
    while (nCount - nLow >= 9)
    {
        int nMid = (nLow + nCount) / 2;
        int nResult = pfnCompare(pContext, pKey, pBase + nMid * nSize);
        if (nResult == 0)
        {
            bFound = true;
            nLow = nMid + 1;
        }
        else if (nResult < 0)
            nCount = nMid;
        else
            nLow = nMid;
        // non-original: a use of the result that leaves no code.
        if (nResult)
        {
            _ReadWriteBarrier();
        }
    }
    for (; nLow < nCount; ++nLow)
    {
        int nResult = pfnCompare(pContext, pKey, pBase + nLow * nSize);
        if (nResult == 0)
            bFound = true;
        else if (nResult < 0)
            break;
    }
    return bFound ? nLow - 1 : ~nLow;
}

// Stable insertion sort of nCount elements of nSize bytes, finding each place by binary search; pTemp holds one element.
// 0x0000000141436020
void sub_0000000141436020(char* pBase, int nCount, int nSize, Compare_141436020 pfnCompare, void* pContext, void* pTemp)
{
    for (int i = 1; i < nCount; ++i)
    {
        char* pKey = pBase + (long long)i * nSize;
        int nFound = Search_141436020(pBase, i, nSize, pfnCompare, pContext, pKey);
        int nInsert = nFound < 0 ? ~nFound : nFound + 1;
        if (nInsert < i)
        {
            char* pSlot = pBase + nInsert * nSize;
            memcpy(pTemp, pKey, nSize);
            memcpy(pSlot + nSize, pSlot, (long long)(i - nInsert) * nSize);
            memcpy(pSlot, pTemp, nSize);
        }
    }
}
